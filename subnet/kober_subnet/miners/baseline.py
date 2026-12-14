"""Deterministic baseline: a leaf-pattern template, else one corpus retrieval.

The answer is a function of the task alone (the object, the symbol, the
context header, the tier). It does not read ``secret.c`` or the dev seed.

1. Leaf patterns. If the target function is a short straight-line body with
   no relocations, and it is one of the shapes GCC 13 emits for a small
   integer function (return a constant, a parameter, or one operation on
   those), emit that C. The same source, compiled at the task's tier,
   reproduces the bytes for the shapes covered by ``match_leaf``.
2. Retrieval. Otherwise rank the public corpus (``corpus/units``, not the
   sample secrets) by the header attack's IDF containment of each unit's
   stripped header in ``context.h``, rename the best unit's function to the
   task symbol, and submit that translation unit. It does not include
   ``context.h``: a corpus unit is already a complete file, and including
   the task header would redeclare its types.
3. Stub. A signature-correct ``return 0`` (or ``return`` if the function is
   void) is always a candidate, so something compiles when retrieval does not.

When a checker is available, each candidate is compiled with
``kober.checker.check`` and the best verdict is the answer (exact, then m).
Without a checker the answer is the pattern if there is one, else the
retrieval, else the stub.
"""

from __future__ import annotations

import re
from dataclasses import dataclass

from kober.checker.elf import ExtractError

from ..protocol import TaskRequest
from .strategy import AutoChecker, rank_verdict

# A leaf we are willing to rewrite. Longer functions are left to retrieval.
_MAX_INSNS = 16
_BUILTINS = frozenset({
    "void", "char", "short", "int", "long", "float", "double", "signed", "unsigned", "_Bool",
})
_RET_DEST = ("eax", "rax")
_ARG_REGS = (
    ("edi", "rdi", "dil"),
    ("esi", "rsi", "sil"),
    ("edx", "rdx", "dl"),
    ("ecx", "rcx", "cl"),
    ("r8d", "r8", "r8b"),
    ("r9d", "r9", "r9b"),
)
# Longer names first so `r8d` is not read as `r8`.
_REG_TOKENS = tuple(
    sorted(
        (
            (reg, token)
            for index, regs in enumerate(_ARG_REGS)
            for reg, token in (
                (regs[0], f"{{a{index}}}"),
                (regs[1], f"{{a{index}}}"),
                (regs[2], f"{{b{index}}}"),
            )
        ),
        key=lambda item: -len(item[0]),
    )
)
_REG_TOKEN = dict(_REG_TOKENS)
_REG_RE = re.compile(r"\b(?:%s)\b" % "|".join(re.escape(reg) for reg, _token in _REG_TOKENS))

_default: BaselineStrategy | None = None


@dataclass(frozen=True)
class Signature:
    """The task symbol's prototype, as spelled for a candidate.

    ``spelling`` is the declarator with parameter names in the right place
    (``t17 v0[64]``, not ``t17 [64] v0``). When it is empty, ``declarator``
    joins ``params`` in the simple ``type name`` form.
    """

    ret: str
    params: tuple[tuple[str, str], ...]
    spelling: str = ""

    def declarator(self, symbol: str) -> str:
        if self.spelling:
            return self.spelling
        args = ", ".join(f"{typ} {name}" for typ, name in self.params) if self.params else "void"
        return f"{self.ret} {symbol}({args})"

    def integer_return(self) -> bool:
        ret = self.ret.strip()
        if any(ch in ret for ch in "*[]") or ret.startswith(("struct ", "union ", "enum ")):
            return False
        if ret in {"void", "float", "double"} or ret.startswith(("float ", "double ")):
            return False
        return bool(ret)


def parse_signature(header: str, symbol: str) -> Signature | None:
    """The prototype of ``symbol`` in ``header``, or None if it is not there."""
    if not header.strip():
        return None
    from kober.taskgen import cfront
    from pycparser import c_ast

    try:
        ast = cfront.parse(header)
    except cfront.ParseError:
        return None
    for node in ast.ext:
        decl = node.decl if isinstance(node, c_ast.FuncDef) else node
        if not isinstance(decl, c_ast.Decl) or decl.name != symbol:
            continue
        func = decl.type
        if not isinstance(func, c_ast.FuncDecl):
            continue
        ret = _return_spelling(decl, symbol)
        params = []
        for param in func.args.params if func.args is not None else []:
            spelled = _param(param, len(params))
            if spelled is not None:
                params.append(spelled)
        return Signature(ret, tuple(params), _named_declarator(decl))
    return None


def _return_spelling(decl, symbol: str) -> str:
    from kober.taskgen import cfront

    text = cfront.generate(decl).strip().rstrip(";").strip()
    head, _args = _split_params(text)
    if head.endswith(symbol):
        ret = head[: -len(symbol)].strip()
        if ret:
            return ret
    return "int"


def _split_params(text: str) -> tuple[str, str]:
    if not text.endswith(")"):
        return text, ""
    depth = 0
    for index in range(len(text) - 1, -1, -1):
        char = text[index]
        if char == ")":
            depth += 1
        elif char == "(":
            depth -= 1
            if depth == 0:
                return text[:index].rstrip(), text[index + 1 : -1]
    return text, ""


def _named_declarator(decl) -> str:
    """The function declarator with a name on every unnamed parameter.

    Generating each parameter on its own puts the name after an array
    (``t17 [64] v0``), which is not C. Generating the whole declaration
    after the name is written into the innermost type node spells
    ``t17 v0[64]``.
    """
    import copy

    from pycparser import c_ast

    from kober.taskgen import cfront

    decl = copy.deepcopy(decl)
    if not isinstance(decl.type, c_ast.FuncDecl):
        return ""
    raw = decl.type.args.params if decl.type.args is not None else []
    named = []
    index = 0
    for param in raw:
        if isinstance(param, c_ast.EllipsisParam):
            named.append(param)
            continue
        if _is_void_param(param):
            named.append(param)
            continue
        if isinstance(param, c_ast.Decl) and param.name:
            named.append(param)
        else:
            named.append(_param_with_name(param, f"v{index}"))
        index += 1
    if decl.type.args is not None:
        decl.type.args.params = named
    node = decl.type
    while not isinstance(node, c_ast.TypeDecl):
        node = node.type
    node.declname = decl.name
    return cfront.generate(decl).strip().rstrip(";").strip()


def _is_void_param(node) -> bool:
    from kober.taskgen import cfront
    from pycparser import c_ast

    if isinstance(node, c_ast.EllipsisParam):
        return False
    return cfront.generate(node).strip().rstrip(";").strip() == "void"


def _param_with_name(param, name: str):
    import copy

    from pycparser import c_ast

    typ = copy.deepcopy(param.type)
    node = typ
    while not isinstance(node, c_ast.TypeDecl):
        node = node.type
    node.declname = name
    return c_ast.Decl(name, [], [], [], [], typ, None, None)


def _param(node, index: int) -> tuple[str, str] | None:
    from kober.taskgen import cfront
    from pycparser import c_ast

    if isinstance(node, c_ast.EllipsisParam):
        return None
    spelled = cfront.generate(node).strip().rstrip(";").strip()
    if isinstance(node, c_ast.Decl) and node.name:
        if spelled.endswith(node.name):
            spelled = spelled[: -len(node.name)].strip()
        name = node.name
    else:
        name = f"v{index}"
    if spelled == "void":
        return None
    return spelled, name


def render_function(sig: Signature, symbol: str, body: str, include_header: bool) -> str:
    include = '#include "context.h"\n' if include_header else ""
    return f"{include}{sig.declarator(symbol)}\n{{\n    {body}\n}}\n"


def disassemble(obj: bytes, symbol: str) -> tuple[list[tuple[str, str]], bool]:
    """``(instructions, has_relocation)`` for ``symbol``. Raises ``ExtractError`` if it is not a function."""
    import capstone

    from kober.checker.elf import extract

    image = extract(obj, symbol)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    insns = [(insn.mnemonic, insn.op_str) for insn in md.disasm(image.code, 0)]
    return insns, bool(image.relocs)


def match_leaf(insns: list[tuple[str, str]], params: list[tuple[str, str]] | tuple[tuple[str, str], ...]) -> str | None:
    """A ``return ...;`` statement for a recognized leaf, or None.

    ``params`` is ``(type, name)`` in argument order. The shapes are the ones
    GCC 13 emits at -O0, -O1, -O2 and -Os for a single integer operation;
    anything with a call, a branch, a relocation or a stack slot we did not
    see stored is refused.
    """
    if not insns or len(insns) > _MAX_INSNS or insns[-1] != ("ret", ""):
        return None
    if any(mnemonic.startswith("j") or mnemonic == "call" for mnemonic, _op in insns):
        return None
    peeled = _peel(insns[:-1])
    if peeled is None:
        return None
    # Only registers that really are parameters are abstracted. GCC -O0 reuses
    # edx as a temporary after it has spilled the arguments, and edx is also
    # the third argument register.
    n_params = len(params)
    body = [(mnemonic, _abstract(op, n_params)) for mnemonic, op in peeled]
    return _body_to_return(body, list(params))


def _peel(body: list[tuple[str, str]]) -> list[tuple[str, str]] | None:
    """Drop an -O0 frame and rewrite ``[rbp - N]`` back to the register that was stored there."""
    ops = [(m, o) for m, o in body if m not in {"nop", "endbr64", "endbr32"}]
    if len(ops) >= 2 and ops[0] == ("push", "rbp") and ops[1] == ("mov", "rbp, rsp"):
        if not ops or ops[-1] not in {("pop", "rbp"), ("leave", "")}:
            return None
        mid = ops[2:-1]
        slots: dict[str, str] = {}
        out = []
        for mnemonic, op in mid:
            stored = re.fullmatch(r"(?:dword|qword) ptr \[rbp - (\d+)\], (\w+)", op)
            if mnemonic == "mov" and stored:
                offset, reg = stored.group(1), stored.group(2)
                if _reg_index(reg) is None:
                    return None
                if offset in slots and slots[offset] != reg:
                    return None
                slots[offset] = reg
                continue
            try:
                rewritten = re.sub(
                    r"(?:dword|qword) ptr \[rbp - (\d+)\]",
                    lambda match: slots[match.group(1)],
                    op,
                )
            except KeyError:
                return None
            if "ptr" in rewritten or "rbp" in rewritten or "rsp" in rewritten:
                return None
            out.append((mnemonic, rewritten))
        return out
    if any("ptr" in op or "rbp" in op or "rsp" in op for _m, op in ops):
        return None
    return ops


def _reg_index(reg: str) -> int | None:
    for index, regs in enumerate(_ARG_REGS):
        if reg in regs:
            return index
    return None


def _abstract(op: str, n_params: int) -> str:
    op = re.sub(r"\b0x[0-9a-fA-F]+\b", lambda match: str(int(match.group(0), 16)), op)

    def replace(match: re.Match) -> str:
        token = _REG_TOKEN[match.group(0)]
        index = int(token[2:-1])  # "{a0}" / "{b0}"
        if index >= n_params:
            return match.group(0)
        return token

    return _REG_RE.sub(replace, op)


def _body_to_return(body: list[tuple[str, str]], params: list[tuple[str, str]]) -> str | None:
    names = [name for _typ, name in params]

    def arg(token: str) -> str | None:
        match = re.fullmatch(r"\{[ab](\d+)\}", token)
        if match is None:
            return None
        index = int(match.group(1))
        if index >= len(names):
            return None
        return names[index]

    def imm(token: str) -> str | None:
        if re.fullmatch(r"-?\d+", token):
            return str(int(token))
        return None

    def param_ok(token: str, *, unsigned: bool | None) -> bool:
        match = re.fullmatch(r"\{[ab](\d+)\}", token)
        if match is None or arg(token) is None:
            return False
        typ = params[int(match.group(1))][0]
        if unsigned is None:
            return True
        return _is_unsigned(typ) if unsigned else not _is_unsigned(typ)

    if body == [("xor", "eax, eax")] or body == [("xor", "rax, rax")]:
        return "return 0;"
    if len(body) == 1 and body[0][0] == "mov":
        dest, _, src = _split_ops(body[0][1])
        if dest in _RET_DEST and imm(src) is not None:
            return f"return {imm(src)};"
        if dest in _RET_DEST and arg(src) is not None:
            return f"return {arg(src)};"
    if len(body) == 1 and body[0][0] == "movzx":
        dest, _, src = _split_ops(body[0][1])
        if dest == "eax" and src.startswith("{b") and arg(src) is not None:
            return f"return {arg(src)} & 255;"
    if len(body) == 1 and body[0][0] == "lea":
        text = _lea(body[0][1], arg, imm)
        if text is not None:
            return text
    if len(body) == 2 and body[0][0] == "mov":
        dest, _, src = _split_ops(body[0][1])
        if dest in _RET_DEST and arg(src) is not None:
            kind, op = body[1]
            op_dest, _, op_src = _split_ops(op)
            if kind == "neg" and op_dest in _RET_DEST and op_src == "":
                return f"return -{arg(src)};"
            if kind == "movzx" and op == "eax, al":
                return f"return {arg(src)} & 255;"
            number = imm(op_src)
            spell = {"add": "+", "sub": "-", "xor": "^", "and": "&", "or": "|", "shl": "<<", "shr": ">>", "sar": ">>"}
            if kind in spell and op_dest in _RET_DEST and number is not None:
                if kind == "shr" and not param_ok(src, unsigned=True):
                    return None
                if kind == "sar" and not param_ok(src, unsigned=False):
                    return None
                return f"return {arg(src)} {spell[kind]} {number};"
    if body == [("mov", "edx, {a0}"), ("mov", "eax, {a1}"), ("add", "eax, edx")] and len(names) >= 2:
        return f"return {names[0]} + {names[1]};"
    return None


def _split_ops(op: str) -> tuple[str, str, str]:
    dest, sep, src = op.partition(", ")
    if not sep:
        return op, "", ""
    return dest, sep, src


def _lea(op: str, arg, imm) -> str | None:
    dest, _, mem = _split_ops(op)
    if dest not in _RET_DEST:
        return None
    scale = re.fullmatch(r"\[\{a(\d+)\}\*(\d+)\]", mem)
    if scale:
        index = int(scale.group(1))
        factor = int(scale.group(2))
        shifts = {2: 1, 4: 2, 8: 3}
        name = arg("{a%d}" % index)
        if name is None or factor not in shifts:
            return None
        return f"return {name} << {shifts[factor]};"
    binary = re.fullmatch(r"\[(\{a\d+\}) \+ (\{a\d+\}|-?\d+)\]", mem)
    if binary:
        left = arg(binary.group(1))
        right_tok = binary.group(2)
        right = arg(right_tok) if right_tok.startswith("{") else imm(right_tok)
        if left is None or right is None:
            return None
        return f"return {left} + {right};"
    minus = re.fullmatch(r"\[(\{a\d+\}) - (\d+)\]", mem)
    if minus:
        left = arg(minus.group(1))
        if left is None:
            return None
        return f"return {left} - {minus.group(2)};"
    return None


def _is_unsigned(typ: str) -> bool:
    words = typ.split()
    if "unsigned" in words:
        return True
    head = words[-1] if words else ""
    return head.startswith("uint") or head in {"size_t", "uintptr_t"}


def interesting_immediates(insns: list[tuple[str, str]]) -> list[str]:
    """Decimal immediates from the disassembly, stack slots dropped, first-seen order, at most 16."""
    stack = set()
    for _mnemonic, op in insns:
        for match in re.finditer(r"rbp\s*-\s*(0x[0-9a-fA-F]+|\d+)", op):
            stack.add(str(int(match.group(1), 0)))
    out = []
    seen = set()
    for _mnemonic, op in insns:
        for token in re.findall(r"\b(?:0x[0-9a-fA-F]+|\d+)\b", op):
            value = int(token, 0)
            if value > 0x7FFFFFFF:
                continue
            text = str(value)
            if text in stack or text in seen:
                continue
            seen.add(text)
            out.append(text)
            if len(out) == 16:
                return out
    return out


class BaselineStrategy:
    """Pattern, then public-corpus retrieval, then a stub. See the module docstring."""

    name = "baseline"

    def __init__(self, corpus=None, index=None, checker="auto", disassemble_fn=None, retrieve_k: int = 1):
        self._corpus = corpus
        self._index = index
        self._disassemble = disassemble_fn
        self._retrieve_k = retrieve_k
        if checker == "auto":
            self._checker = AutoChecker()
        else:
            self._checker = checker

    def warm(self) -> None:
        """Build the corpus header index now, so the first task does not pay for it."""
        self._public()

    def solve(self, task: TaskRequest, hotkey: str) -> str:
        """C source for ``task``. ``hotkey`` is unused: every miner gets the same answer for the same task."""
        del hotkey
        candidates = self.candidates(task)
        checker = self._checker
        if checker is None:
            return candidates[0]
        best = candidates[0]
        best_rank = (-1, 0, 0.0)
        for source in candidates:
            verdict = checker(task, source)
            if verdict is None:
                return best if best_rank[0] >= 0 else candidates[0]
            rank = rank_verdict(verdict)
            if rank > best_rank:
                best, best_rank = source, rank
                if rank[1] == 1:
                    return best
        return best

    def candidates(self, task: TaskRequest) -> list[str]:
        out = []
        pattern = self._pattern(task)
        if pattern:
            out.append(pattern)
        retrieved = self._retrieve(task)
        if retrieved and retrieved not in out:
            out.append(retrieved)
        stub = self._stub(task)
        if stub not in out:
            out.append(stub)
        return out

    def _insns(self, task: TaskRequest) -> tuple[list[tuple[str, str]], bool]:
        try:
            if self._disassemble is not None:
                return self._disassemble(task)
            return disassemble(task.object_bytes, task.symbol)
        except (ExtractError, ValueError, OSError):
            return [], True

    def _pattern(self, task: TaskRequest) -> str | None:
        insns, has_reloc = self._insns(task)
        if has_reloc or not insns:
            return None
        sig = parse_signature(task.context_header, task.symbol)
        if sig is None or not sig.integer_return():
            return None
        body = match_leaf(insns, sig.params)
        if body is None:
            return None
        # A header of only a prototype does not change the bytes, but a
        # typedef the signature uses has to be visible. Include it only then.
        include = bool(task.context_header.strip()) and _needs_header(sig)
        return render_function(sig, task.symbol, body, include)

    def _retrieve(self, task: TaskRequest) -> str | None:
        if not task.context_header.strip():
            return None
        corpus, index = self._public()
        try:
            scores = index.scores(task.context_header)
        except Exception:
            return None
        if not scores:
            return None
        from kober.floor.retrieve import rename_function

        ranked = sorted(scores, key=lambda row: (-row[0], -row[1], row[2]))[: self._retrieve_k]
        for _containment, _hit, unit_id in ranked:
            unit = corpus.by_id.get(unit_id)
            if unit is None:
                continue
            text = rename_function(unit.text, unit.function, task.symbol)
            if len(text.encode("utf-8")) > 64 * 1024:
                continue
            if re.search(rf"\b{re.escape(task.symbol)}\b", text):
                if not text.endswith("\n"):
                    text += "\n"
                return text
        return None

    def _stub(self, task: TaskRequest) -> str:
        sig = parse_signature(task.context_header, task.symbol) if task.context_header else None
        if sig is None:
            sig = Signature("int", (("int", "v0"),))
        body = "return;" if sig.ret.strip() == "void" else "return 0;"
        include = bool(task.context_header.strip())
        return render_function(sig, task.symbol, body, include)

    def _public(self):
        if self._corpus is None:
            from kober.taskgen.corpus import Corpus

            self._corpus = Corpus()
        if self._index is None:
            from kober.taskgen.attacks.header import HeaderIndex

            self._index = HeaderIndex(self._corpus)
        return self._corpus, self._index


def _needs_header(sig: Signature) -> bool:
    words = set(sig.ret.split())
    for typ, _name in sig.params:
        words.update(typ.split())
    return not words <= _BUILTINS


def build_strategy() -> BaselineStrategy:
    """The process-wide baseline. The header index is built on first use."""
    global _default
    if _default is None:
        _default = BaselineStrategy()
    return _default


def solve(task: TaskRequest, hotkey: str) -> str:
    return build_strategy().solve(task, hotkey)

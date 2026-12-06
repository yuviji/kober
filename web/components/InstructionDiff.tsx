import type { Instruction } from "@/lib/types";
import styles from "./judge.module.css";

type Props = {
  instructions: Instruction[];
  targetLabel: string;
  candidateLabel: string;
};

function Asm({ text }: { text: string | null }) {
  if (text === null) return <span className={styles.absent}>none</span>;
  const space = text.indexOf(" ");
  if (space < 0) return <span className={styles.mnemonic}>{text}</span>;
  return (
    <>
      <span className={styles.mnemonic}>{text.slice(0, space)}</span>
      <span className={styles.operands}>{text.slice(space + 1)}</span>
    </>
  );
}

/** Target vs candidate disassembly, one row per target instruction. */
export function InstructionDiff({ instructions, targetLabel, candidateLabel }: Props) {
  return (
    <table className={styles.diff}>
      <thead>
        <tr>
          <th scope="col" className={styles.colOffset}>
            Offset
          </th>
          <th scope="col" className={styles.colBytes}>
            Bytes
          </th>
          <th scope="col">{targetLabel}</th>
          <th scope="col">{candidateLabel}</th>
          <th scope="col" className={styles.colState}>
            <span className={styles.srOnly}>State</span>
          </th>
        </tr>
      </thead>
      <tbody>
        {instructions.map((ins) => (
          <tr key={ins.offset} className={ins.match ? styles.rowMatch : styles.rowMiss}>
            <td className={styles.colOffset}>{ins.offset.toString(16).padStart(2, "0")}</td>
            <td className={styles.colBytes}>{ins.bytes}</td>
            <td className={styles.asm}>
              <Asm text={ins.asm_target} />
            </td>
            <td className={styles.asm}>
              <Asm text={ins.asm_candidate} />
            </td>
            <td className={styles.colState}>
              <span aria-hidden="true">{ins.match ? "=" : "≠"}</span>
              <span className={styles.srOnly}>{ins.match ? "match" : "differs"}</span>
            </td>
          </tr>
        ))}
      </tbody>
    </table>
  );
}

import type { ReactNode } from "react";
import { ByteGrid } from "@/components/ByteGrid";
import { CodeBlock } from "@/components/CodeBlock";
import { CopyLine } from "@/components/CopyLine";
import { ShellCommand } from "@/components/ShellCommand";
import { InstructionDiff } from "@/components/InstructionDiff";
import { TestnetSlot } from "@/components/TestnetSlot";
import { VerdictRecord } from "@/components/VerdictRecord";
import { heroPair as pair, testnetState } from "@/lib/data";
import styles from "./page.module.css";

const byteCount = pair.target_hex.length / 2;
const instructionCount = pair.instructions.length;
const matchedInstructions = pair.instructions.filter((i) => i.match).length;
const section = `.text.${pair.symbol}`;

const compileCommand = `gcc-13 ${pair.flags} target.c -o target.o`;
const stockCommand =
  `for f in target recovered; do gcc-13 ${pair.flags} $f.c -o $f.o && ` +
  `objcopy -O binary --only-section=${section} $f.o $f.bin; done && ` +
  `cmp target.bin recovered.bin && echo match && sha256sum target.bin`;
const checkerCommand = `kober verify target.o recovered.c --symbol ${pair.symbol} --opt ${pair.flags_tier.slice(1)}`;

function Section({
  n,
  title,
  children,
}: {
  n: number;
  title: string;
  children: ReactNode;
}) {
  return (
    <section className={styles.section} aria-labelledby={`s${n}`}>
      <h2 id={`s${n}`} className={styles.heading}>
        <span className={styles.numeral}>{n}</span>
        {title}
      </h2>
      {children}
    </section>
  );
}

export default function Home() {
  return (
    <>
      <main className={styles.main}>
        <header className={styles.hero}>
          <p className={styles.wordmark}>Kober</p>
          <h1 className={styles.title}>Different C. The same {byteCount} bytes.</h1>
          <p className={styles.lede}>
            Kober is a Bittensor subnet that pays for matching decompilation: C source that,
            compiled with a pinned GCC, reproduces a function&rsquo;s machine code byte for byte.
            Validators compile and compare. They never run miner code and never judge style.
          </p>
        </header>

        <Section n={1} title="The function">
          <p className={styles.prose}>
            A byte hash, written the obvious way. In a real task this source stays private: a miner
            only ever sees what it compiles to. We show it here so you can check the match.
          </p>
          <CodeBlock filename="target.c" code={pair.target_c} />
        </Section>

        <Section n={2} title="The pinned compile">
          <dl className={styles.facts}>
            <div>
              <dt>Toolchain</dt>
              <dd>{pair.toolchain_id}</dd>
            </div>
            <div>
              <dt>Flag tier</dt>
              <dd>{pair.flags_tier}</dd>
            </div>
            <div>
              <dt>Section</dt>
              <dd>{section}</dd>
            </div>
          </dl>
          <pre className={styles.command}>
            <ShellCommand command={compileCommand} />
          </pre>
          <p className={styles.prose}>
            Every task fixes the compiler and the flags. A different compiler or flag tier is a
            different task. <code>-ffunction-sections</code> gives <code>{pair.symbol}</code> its
            own section, so its bytes can be cut out exactly.
          </p>
        </Section>

        <Section n={3} title="The bytes, and a match">
          <div className={styles.split}>
            <div>
              <p className={styles.prose}>
                What the miner receives: {byteCount} bytes of <code>{section}</code>.
              </p>
              <ByteGrid hex={pair.target_hex} label={`${byteCount} target bytes in hex`} />
            </div>
            <div>
              <p className={styles.prose}>
                A different function: a countdown loop that walks a pointer, and a shift and
                subtract where the target multiplies. Written by hand to show the check, not by a
                miner.
              </p>
              <CodeBlock filename="recovered.c" code={pair.recovered_c} />
            </div>
          </div>

          <p className={pair.verdict.exact ? styles.resultMatch : styles.resultMiss}>
            {pair.verdict.exact
              ? `Matched. ${byteCount} of ${byteCount} bytes equal, no relocations.`
              : `No match. ${matchedInstructions} of ${instructionCount} instructions equal.`}
          </p>
          <p className={styles.hash}>sha256 {pair.target_sha256}</p>

          <div className={styles.diffWrap}>
            <InstructionDiff
              instructions={pair.instructions}
              targetLabel="target.o"
              candidateLabel="recovered.o"
            />
          </div>

          <h3 className={styles.subheading}>Verdict record</h3>
          <VerdictRecord verdict={pair.verdict} />
          <p className={styles.note}>
            Produced by <code>scripts/make-pair.sh</code> with stock binutils. The checker
            (allow-list, sandbox, relocation masking) replaces it before any testnet verdict.
          </p>
        </Section>

        <Section n={4} title="A testnet miner match">
          <TestnetSlot state={testnetState} />
        </Section>

        <Section n={5} title="Verify it yourself">
          <p className={styles.prose}>
            Save the two files above as <code>target.c</code> and <code>recovered.c</code>, then run
            this with GCC 13 and binutils:
          </p>
          <CopyLine command={stockCommand} label="verify command" />
          <p className={styles.outputLabel}>Expected output</p>
          <pre className={styles.output}>
            {`match\n${pair.target_sha256}  target.bin`}
          </pre>
          <p className={styles.note}>
            That is the hash in step 3, from Debian gcc-13 13.3.0-16 on x86-64. Other GCC 13 builds
            may emit different bytes.
          </p>

          <h3 className={styles.subheading}>Coming with the checker</h3>
          <pre className={styles.command}>
            <ShellCommand command={checkerCommand} />
          </pre>
          <p className={styles.note}>
            The <code>kober</code> CLI adds the source allow-list and relocation masking to the same
            comparison. It is not released yet.
          </p>
        </Section>
      </main>

      <footer className={styles.footer}>Kober team</footer>
    </>
  );
}

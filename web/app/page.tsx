import Image from "next/image";
import { Lock } from "@/components/Lock";
import { TestnetReadout } from "@/components/TestnetRound";
import { Verify } from "@/components/Verify";
import { featuredRound, heroPair as pair, nearMiss, seasonPin, testnetState } from "@/lib/data";
import styles from "./page.module.css";

const section = `.text.${pair.symbol}`;
const nearResult = nearMiss.verify.lines.find((l) => /^(MATCH|NO MATCH)\b/.test(l.text));
const ranOnPin = pair.verify.varying === seasonPin.checker_version;

function Mark() {
  return (
    <svg width="18" height="18" viewBox="0 0 16 16" aria-hidden="true" className={styles.mark}>
      <g fill="currentColor">
        {[1, 4, 7, 10, 13].map((x) => (
          <rect key={`a${x}`} x={x} y={5} width={2} height={2} />
        ))}
        {[1, 4, 7, 10, 13].map((x) => (
          <rect key={`b${x}`} x={x} y={9} width={2} height={2} />
        ))}
      </g>
    </svg>
  );
}

export default function Home() {
  const match = testnetState.match;
  const v = pair.verdict;
  const record: [string, string][] = [
    ["task_id", v.task_id],
    ["hotkey", v.hotkey ?? "null"],
    ["exact", String(v.exact)],
    ["m", v.m.toFixed(1)],
    ["reject_reason", v.reject_reason ?? "null"],
    ["checker_version", v.checker_version],
  ];

  return (
    <>
      <header className={styles.header}>
        <div className={styles.bar}>
          <p className={styles.wordmark}>
            <Mark />
            Kober
          </p>
          <p className={styles.aside}>No wallet. Nothing to sign.</p>
        </div>
      </header>

      <main className={styles.main}>
        <section className={styles.hero} aria-labelledby="title">
          <h1 id="title" className={styles.title}>
            Different C. The same bytes.
          </h1>
          <p className={styles.lede}>
            Kober is a Bittensor subnet that pays for C that compiles to a target&rsquo;s exact bytes.
            {match && (
              <>
                {" "}
                <a href="#testnet">
                  A testnet miner matched a {match.instruction_count}-instruction function in round {match.round}.
                </a>
              </>
            )}
          </p>
          <Lock pair={pair} near={nearMiss} />
        </section>

        <section className={styles.section} aria-labelledby="verify">
          <h2 id="verify" className={styles.heading}>
            Check it yourself
          </h2>
          <p className={styles.prose}>
            Needs Linux (x86-64 or arm64), <code>uv</code> and a checkout of the repo; the sandbox
            uses bubblewrap and <code>prlimit</code> (<code>docs/checker.md</code>). On a Mac, run the
            same line inside the repo&rsquo;s Linux container with <code>scripts/dev/linux.sh</code>{" "}
            (needs Docker; first run: <code>docs/dev.md</code>). Natively on macOS the checker refuses
            to start.
          </p>
          <Verify run={pair.verify} />
          <p className={styles.prose}>
            <code>exact: true</code> and <code>m: 1.0</code> will match. The dotted{" "}
            <code>checker_version</code> names the toolchain build that ran the check
            {ranOnPin ? "; this run used the Season pin, so yours matches only on the same build." : ", so yours will name your own build."}
          </p>
          {nearResult && (
            <p className={styles.prose}>
              Swap <code>recovered.c</code> for <code>near.c</code> and the same check prints{" "}
              <code>{nearResult.text}</code> and exits {nearMiss.verify.exit_code}.
            </p>
          )}
        </section>

        <section className={styles.section} aria-labelledby="testnet">
          <h2 id="testnet" className={styles.heading}>
            NetUID {testnetState.netuid} on testnet
          </h2>
          <TestnetReadout state={testnetState} round={featuredRound} />
        </section>

        <section className={styles.section} aria-labelledby="pinned">
          <h2 id="pinned" className={styles.heading}>
            The pinned compile
          </h2>
          <div className={styles.pinned}>
            <Image
              src="/art/pinned-toolchain@2x.webp"
              alt=""
              width={240}
              height={165}
              className={styles.plate}
            />
            <div>
              <p className={styles.prose}>
                Validators compile and compare. They never run miner code and never judge style.
                Every task fixes the compiler and the flags, so a candidate reproduces the bytes or it
                does not.
              </p>
            </div>
          </div>
          <dl className={styles.spec}>
            <div>
              <dt>Toolchain</dt>
              <dd>{seasonPin.toolchain_id}</dd>
            </div>
            <div>
              <dt>Checker</dt>
              <dd>{seasonPin.checker_version}</dd>
            </div>
            <div>
              <dt>Section</dt>
              <dd>{section}</dd>
            </div>
            <div>
              <dt>Flags</dt>
              <dd>{pair.flags}</dd>
            </div>
          </dl>

          <h3 className={styles.subheading}>The verdict record for {pair.symbol}</h3>
          <p className={styles.prose}>
            Every judged answer produces this record. Two honest validators write the same one.
          </p>
          <dl className={styles.record}>
            {record.map(([k, val]) => (
              <div key={k}>
                <dt>{k}</dt>
                <dd>{val}</dd>
              </div>
            ))}
          </dl>
        </section>
      </main>

      <footer className={styles.footer}>
        <p>
          <span className={styles.footName}>Kober</span>, said KOH-ber: it rhymes with
          &ldquo;sober&rdquo;, not &ldquo;Cobra&rdquo;.
        </p>
        <p>Named for Alice Kober, whose card-file work on Linear B made the decipherment possible.</p>
        <p className={styles.event}>Bittensor Global Hackathon 2026 · Track 1</p>
      </footer>
    </>
  );
}

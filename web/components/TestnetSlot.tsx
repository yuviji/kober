import type { TestnetState } from "@/lib/types";
import { VerdictRecord } from "./VerdictRecord";
import styles from "./judge.module.css";

/** The live testnet match, or a plain statement that there is none yet. */
export function TestnetSlot({ state }: { state: TestnetState }) {
  const { match } = state;
  if (!match) {
    return (
      <div className={styles.empty}>
        <p className={styles.emptyTitle}>Testnet subnet not registered yet.</p>
        <p>
          Once it is, this shows the first match a miner lands on testnet: the NetUID, the block,
          the miner&rsquo;s hotkey and the verdict record its validator wrote.
        </p>
      </div>
    );
  }
  return (
    <div>
      <dl className={styles.chainFacts}>
        <div>
          <dt>NetUID</dt>
          <dd>{match.netuid}</dd>
        </div>
        <div>
          <dt>Block</dt>
          <dd>{match.block}</dd>
        </div>
        <div>
          <dt>Miner hotkey</dt>
          <dd className={styles.hotkey}>{match.hotkey}</dd>
        </div>
      </dl>
      <VerdictRecord verdict={match.verdict} />
    </div>
  );
}

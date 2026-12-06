import styles from "./judge.module.css";

const PER_ROW = 8;

type Props = {
  hex: string;
  label: string;
};

/** A hex dump of a function's bytes, 8 per row, with offsets. */
export function ByteGrid({ hex, label }: Props) {
  const bytes = hex.match(/../g) ?? [];
  const rows: string[][] = [];
  for (let i = 0; i < bytes.length; i += PER_ROW) rows.push(bytes.slice(i, i + PER_ROW));

  return (
    <pre className={styles.byteGrid} aria-label={label}>
      {rows.map((row, r) => (
        <span key={r} className={styles.byteRow}>
          <span className={styles.offset}>{(r * PER_ROW).toString(16).padStart(4, "0")}</span>
          {row.join(" ")}
          {"\n"}
        </span>
      ))}
    </pre>
  );
}

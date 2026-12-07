import styles from "./judge.module.css";

type Props = {
  filename: string;
  code: string;
};

export function CodeBlock({ filename, code }: Props) {
  return (
    <figure className={styles.codeBlock}>
      <figcaption className={styles.filename}>{filename}</figcaption>
      <pre className={styles.code}>
        <code>{code.trimEnd()}</code>
      </pre>
    </figure>
  );
}

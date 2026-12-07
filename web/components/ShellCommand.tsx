import { Fragment } from "react";

/**
 * A shell command that wraps only between words, so a flag such as
 * -fno-stack-protector never splits at its hyphens on a narrow screen.
 */
export function ShellCommand({ command }: { command: string }) {
  return (
    <code>
      {command.split(" ").map((word, i) => (
        <Fragment key={i}>
          {i > 0 && " "}
          <span style={{ whiteSpace: "nowrap" }}>{word}</span>
        </Fragment>
      ))}
    </code>
  );
}

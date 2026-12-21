import Link from "next/link";

export default function NotFound() {
  return (
    <main style={{ maxWidth: 640, margin: "0 auto", padding: "96px 24px" }}>
      <h1 style={{ margin: 0, fontSize: 22, lineHeight: "28px", fontWeight: 600 }}>No entry here.</h1>
      <p>
        This page is not in the card file. <Link href="/">Back to the check</Link>.
      </p>
    </main>
  );
}

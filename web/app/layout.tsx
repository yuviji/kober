import type { Metadata, Viewport } from "next";
import { Geist_Mono, Newsreader } from "next/font/google";
import "./globals.css";

const newsreader = Newsreader({
  subsets: ["latin"],
  axes: ["opsz"],
  style: ["normal"],
  variable: "--font-newsreader",
  display: "swap",
});

const geistMono = Geist_Mono({
  subsets: ["latin"],
  variable: "--font-geist-mono",
  display: "swap",
});

export const metadata: Metadata = {
  title: "Kober: different C, the same bytes",
  description:
    "Kober is a Bittensor subnet that pays for C that compiles to a target's exact bytes. Validators compile in a sandbox and compare; they never run miner code.",
};

export const viewport: Viewport = {
  width: "device-width",
  initialScale: 1,
  themeColor: "#ffffff",
};

// Runs before first paint. With JavaScript on and motion allowed, `km` lets
// the hero start from its pre-lock state; without it (no JS, reduced motion,
// or a bundle that never hydrates) the page shows the end state.
const motionGate = `(function(){var d=document.documentElement;if(matchMedia('(prefers-reduced-motion: reduce)').matches)return;d.classList.add('km');setTimeout(function(){if(!d.dataset.lock)d.classList.remove('km')},3000)})();`;

export default function RootLayout({ children }: LayoutProps<"/">) {
  return (
    <html lang="en" suppressHydrationWarning>
      <head>
        <script dangerouslySetInnerHTML={{ __html: motionGate }} />
      </head>
      <body className={`${newsreader.variable} ${geistMono.variable}`}>{children}</body>
    </html>
  );
}

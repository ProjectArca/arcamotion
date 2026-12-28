# Asset Authenticity & Design-Token Extraction

Never fabricate fake screenshots, generic purple SaaS gradients, or invented CLI commands in a product launch film. Every visual token and artifact must come from the real product.

## 1. Repository & Product Audit Checklist

Before writing a single line of HTML, inspect the actual repo or product surface:

1. **Brand Tokens**:
   - Read `tailwind.config.*`, `globals.css`, `tokens.json`, `theme.ts`, or `README.md` badges.
   - Extract exact hex palette: `bg_canvas`, `bg_surface`, `border_subtle`, `text_primary`, `text_muted`, `brand_accent`, `brand_accent_alt`.
   - Extract font family stack and border-radius system (`6px` sharp dev-tool vs `16px` consumer vs `0px` editorial).
2. **Real Product Assets**:
   - Logo SVG (`logo.svg`, `favicon.svg`, `public/icon.svg`) — inline directly into HTML so it scales cleanly to 4K with zero raster blur.
   - Real CLI help/output (`--help`, `--version`, test summary, benchmark numbers) captured verbatim.
   - Real UI screenshots (`1920x1080` or `2x` Retina PNGs) placed inside crisp framed containers, never stretched or aspect-distorted.
3. **Real Proof Metrics**:
   - Pull exact binary size, latency, throughput, test counts, or star/contributor counts from the repo or verified benchmark reports. Never invent `"10x faster"` without a real source number.

---

## 2. Design-Token Extraction Map (CSS Custom Properties)

Always declare extracted tokens at `:root` so every scene stays visually locked to the real product:

```css
:root {
  /* Extracted directly from target product */
  --brand-bg: #0b0d12;
  --brand-surface: #131722;
  --brand-border: rgba(255, 255, 255, 0.10);
  --brand-fg: #f4f6fb;
  --brand-muted: #8b95a7;
  --brand-accent: #22d3ee;
  --brand-radius: 14px;
  --font-display: "Inter", system-ui, sans-serif;
  --font-mono: "JetBrains Mono", ui-monospace, monospace;
}
```

## 3. Authentic Code & Terminal Rules

- **Real syntax, real flags**: Copy an actual command from `README.md` or `package.json` / `Cargo.toml` / `arca.toml`.
- **No overflowing lines**: Keep terminal lines ≤ 58 chars at 24–28px monospace so nothing wraps awkwardly at 1080p.
- **Readable contrast**: Minimum 7:1 contrast for primary code tokens, 4.5:1 for comments/muted flags.
- **Deterministic typing**: Drive character count from `Math.floor(clamp((t - t0) / dur) * fullStr.length)` plus a deterministic blinking caret `Math.floor(t * 2) % 2 === 0`.

## 4. Verification Gate Before Final Render

Run `arcamotion snapshot index.html --at 0,3,8,15,24,29 -o check.png` and inspect every frame:
- Is the logo crisp and properly padded (never clipped against viewport edges)?
- Are all UI screenshots free of moiré, clipping, or unreadable sub-12px body text?
- Do all numbers, URLs, and package names match the actual repository verbatim?

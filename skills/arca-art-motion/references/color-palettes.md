# Curated Color Palettes (Contrast-Verified for 1080p Video)

Broadcast and H.264 video compression crush muddy mid-tones and bleed oversaturated pure `#ff0000` / `#0000ff`. Use these 10 calibrated, high-contrast palettes.

## Dark Studio Palettes

### 1. Obsidian & Ice (Developer Tools / Compilers)
- **Canvas**: `#080a0f` | **Surface**: `#111622` | **Border**: `rgba(148,163,184,0.18)`
- **Primary Text**: `#f8fafc` | **Muted**: `#94a3b8`
- **Accent 1**: `#38bdf8` (Sky) | **Accent 2**: `#34d399` (Emerald)

### 2. Carbon & Solar Amber (Hardware / AI / Audio)
- **Canvas**: `#0b0a09` | **Surface**: `#171513` | **Border**: `rgba(251,191,36,0.20)`
- **Primary Text**: `#fafaf9` | **Muted**: `#a8a29e`
- **Accent 1**: `#f59e0b` (Amber) | **Accent 2**: `#fb7185` (Coral)

### 3. Midnight Cosmos (Science / Data / 3D)
- **Canvas**: `#070b1a` | **Surface**: `#101935` | **Border**: `rgba(99,102,241,0.24)`
- **Primary Text**: `#f1f5f9` | **Muted**: `#8ea0c6`
- **Accent 1**: `#22d3ee` (Cyan) | **Accent 2**: `#f472b6` (Magenta)

### 4. Terminal Phosphor (Security / CLI / Systems)
- **Canvas**: `#050a08` | **Surface**: `#0d1813` | **Border**: `rgba(52,211,153,0.22)`
- **Primary Text**: `#ecfdf5` | **Muted**: `#6ee7b7`
- **Accent 1**: `#10b981` (Matrix) | **Accent 2**: `#fbbf24` (Warn)

---

## Light Editorial Palettes

### 5. Warm Newsprint (Vox / Explainer / Essay)
- **Canvas**: `#f5f0e6` | **Surface**: `#ffffff` | **Border**: `#ded6c8`
- **Primary Text**: `#18181b` | **Muted**: `#57534e`
- **Accent 1**: `#e11d48` (Crimson) | **Accent 2**: `#f59e0b` (Highlighter)

### 6. Swiss Bone & Vermilion (Ink Press / Typography)
- **Canvas**: `#f2eee5` | **Surface**: `#ebe5d8` | **Border**: `#18181b`
- **Primary Text**: `#141414` | **Muted**: `#52525b`
- **Accent 1**: `#dc2626` (Vermilion) | **Accent 2**: `#1d4ed8` (Cobalt)

### 7. Studio Alabaster (Apple / Clean SaaS)
- **Canvas**: `#f5f5f7` | **Surface**: `#ffffff` | **Border**: `#d2d2d7`
- **Primary Text**: `#1d1d1f` | **Muted**: `#6e6e73`
- **Accent 1**: `#0071e3` (Studio Blue) | **Accent 2**: `#30d158` (Green)

### 8. Financial Salmon (Data Journalism)
- **Canvas**: `#fff1e5` | **Surface**: `#f2dfce` | **Border**: `#ccb4a1`
- **Primary Text**: `#1a1817` | **Muted**: `#66605c`
- **Accent 1**: `#990f3d` (Claret) | **Accent 2**: `#0d7680` (Teal)

---

## Color Calibration Rules for H.264 / YUV 4:2:0

1. **Avoid `#000000` with `#ffffff` hairline text** when thin strokes are used — prefer `#080a0f` + `#f5f7fa` to prevent harsh ringing.
2. **Avoid saturated pure red `#ff0000` on pure black** — 4:2:0 chroma subsampling makes red edges blurry; shift toward coral/vermilion (`#ef4444` or `#f43f5e`) with slightly lifted luminance.
3. **60 / 30 / 10 Rule**: 60% canvas, 30% surface/typography, 10% accent color. When everything is accent-colored, nothing stands out.

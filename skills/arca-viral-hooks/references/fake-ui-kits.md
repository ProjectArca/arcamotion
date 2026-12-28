# Fake UI Hook Kits (7 Ready-to-Use Blueprints)

Drop any of these self-contained Fake UI widgets into the `0.0 – 3.5 s` hook beat of a `9:16` (`1080×1920`) or `16:9` (`1920×1080`) ArcaMotion composition. Adapt border radius, border thickness, and drop shadow to match the active `visual-style` (e.g., `border: 5px solid #111; box-shadow: 10px 10px 0 #111` for `comic-ink`, or soft dark glass for `keynote-glass`).

---

## 1. iOS / Lockscreen Notification Stack
- **Visual**: Rounded banner (`width: 880px`, `padding: 26px 30px`, `border-radius: 28px`) with 56×56 colored app icon badge, bold sender title, timestamp `"now"`, and 1–2 line punchy alert (`"Build failed: Chromium used 14.2 GB RAM"`).
- **Motion**: Drop from `translateY(-140px)` with `easeOutBack` at `t = 0.15 s` (`sfx:pop`), optionally stack a 2nd urgent banner at `t = 1.05 s` pushing the 1st downward.

## 2. iMessage / WhatsApp Live Typing Chat
- **Visual**: Incoming gray bubble on left (`"Wait... how did you render 600 frames in 1 second?"`), followed by animated 3-dot typing indicator (`dotOpacity = 0.3 + 0.7 * Math.sin(t * 9 - i * 1.1)`), then outgoing blue/green reply bubble popping on right (`"Deleted Chromium."`).
- **Motion**: Stagger bubbles at `0.15 s`, `1.10 s` (typing), `2.15 s` (reply pop + `sfx:pop`).

## 3. Fake AI Prompt / Command Bar
- **Visual**: Centered glass/ink search bar (`width: 860px; border-radius: 24px`) with glowing sparkle icon, deterministic typed prompt (`"Render a 45s comic reel without a browser..."`), and a clicking `"Generate ->"` pill button that triggers the scene transition at `t = 2.4 s`.

## 4. OS System Crash / Warning Dialog
- **Visual**: Classic modal box with red/yellow/green traffic lights, bold warning triangle SVG, monospace error code (`ERR_OOM_BROWSER_LIMIT`), and two buttons (`[Cancel]` / `[Switch Now]` highlighted by an animated cursor click).
- **Motion**: Instant slam (`scale(1.12 -> 1.0)`) + `microShake` + `<audio src="sfx:glitch" data-fx="bitcrush=6">`.

## 5. Social Comment Reply Sticker (TikTok / Reels Native Pattern)
- **Visual**: White pill card (`border-radius: 22px`, subtle shadow, crisp avatar circle) reading `"Reply to @dev_alex's comment"` above `"Can this actually run on Linux without Chrome?"`.
- **Motion**: Pop in at `0.10 s` (`rotate(-2deg)`), hold `2.4 s`, then snap-shrink into top-left corner while the answer unfolds full-screen!

## 6. Search Bar Autocomplete Reveal
- **Visual**: Clean search bar typing `"why is video rendering so..."`, triggering 3 dropdown suggestions where row #3 (`"slow in headless browsers"`) highlights in bright accent yellow/cyan.

## 7. Live Slack / Discord Alert Ping
- **Visual**: Dark sidebar-tinted toast with `#releases` channel badge, red unread pill `1 NEW`, and teammate quote (`"@channel: binary size just dropped to 466 KB"`).

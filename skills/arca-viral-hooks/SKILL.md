---
name: arca-viral-hooks
description: Short-form vertical (9:16) retention engineering, 10 scroll-stopping hook formulas, and authentic Fake UI kits (iMessage/WhatsApp chats, iOS notifications, AI prompt bars, OS error modals, social comment replies) for ArcaMotion reels, TikTok, and YouTube Shorts.
---

# ArcaMotion — Viral Hooks, Fake UI Kits & Vertical `9:16`

Use this skill whenever building **high-retention short-form video (`9:16` Reels / TikTok / YouTube Shorts / `4:5` Feed)** or opening any composition with a **Fake UI hook** or **0–3 second pattern interrupt**.

## 1. The 0–3 Second Scroll-Stopper Contract

On vertical feeds, viewers decide within **`0.8 – 1.8 seconds`** whether to swipe away:
1. **Frame 0 Must Already Have a Subject**: Never fade in from black at `t = 0.0 s`! Start with the hook UI/object already visible at `85%+` scale and pop the first trigger event within `0.15 – 0.35 s`.
2. **Visual Reset Every 2.5 – 4.0 Seconds**: Shift panel layout, camera scale, color contrast, or introduce a fresh graphic object before visual attention decays.
3. **Respect Vertical Platform Safe Zones (`1080 × 1920`)**:
   - **Top clearance**: `0..220 px` (notch, Stories/Reels header).
   - **Right rail clearance**: `900..1080 px` (like, comment, share, audio disc).
   - **Bottom chrome clearance**: `1500..1920 px` (username, description, music marquee).
   - **Golden Focal Zone**: Keep primary hooks & captions inside **`x: 64..920`, `y: 240..1460`**.

## 2. Fake UI Hook Architecture (`fake-ui`)

Fake UI hooks work because the human brain reflexively reads familiar interface chrome (notifications, chat bubbles, error dialogs, AI prompts, social replies):
- **Match authentic visual hierarchy** (avatar, timestamp `"now"`, subtle badge dot, realistic concise copy — never 40-word paragraphs inside a notification banner!).
- **Trigger kinetic sound foley**: Pair notification slide-ins with `<audio src="sfx:pop">`, typing dots with `<audio src="sfx:click">`, and OS crash dialogs with `<audio src="sfx:glitch">`.
- **Blend seamlessly into the video's visual style**: Render the Fake UI in crisp glassmorphism for `keynote-glass`, OR thick `#111` ink borders + hard offset shadow for `comic-ink`!

## Deep References

- [references/fake-ui-kits.md](references/fake-ui-kits.md) — 7 copy-paste HTML/CSS Fake UI hook blueprints (iOS Notification Stack, iMessage/WhatsApp Typing Chat, AI Prompt Bar, OS Error/Crash Dialog, Social Comment Reply, Search Autocomplete, Live Slack/DM Ping).
- [references/hook-formulas.md](references/hook-formulas.md) — All 10 scroll-stopper hook formulas with exact `0.0–3.0 s` visual, caption, and SFX choreography.

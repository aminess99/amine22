# Notes for Claude

## Talking with the owner
- Always answer in Moroccan Darija written in **Arabic script** (not Latin letters, not English).

## Video projects: text effects (agreed 2026-12)
Every new video gets animated text entrances/exits, kept light and tied to the voice-over.
- **Entrance:** rise a little from below + fade, or scale 90% -> 100% in ~0.3 s; or words appear one by one right-to-left.
- **Exit:** faster than the entrance (~0.2 s), fade + slight blur.
- **Numbers:** count-up with a small "pop" when it lands (like the 115,000 in the stadium intro).
- **Key word:** one word per sentence turns yellow (#F5B800) or gets underlined when it is spoken.
- Rules:
  1. Only 2–3 effect types per video, and the same effect for the same role (titles / numbers / notes).
  2. Sync to the voice using the word timings (e.g. `projects/stadium/stadium/vo/words.json`).
  3. Text must stay still and readable for at least ~1.5 s.
- Implementation: HyperFrames + GSAP. **Split Arabic by words, never by letters** (letter splitting breaks the joined script).
- Before applying to a full video, first build a small effect library and show a ~10 s test clip for approval.

## Installed skills / tools (2026-12)
See `.claude/skills/README.md`: gsap-skills (official GSAP), iart motion-skills (animation-principles, motion-art-direction,
explainer-video…), impeccable (design critique), video-perception + `.mcp.json` server `claude-video-vision@1.4.0`
(`video_analyze` = cuts / freeze / motion / blur / loudness QA; its `video_watch` needs whisper-cli, so use our Whisper).
**House style stays ours** (owner, 2026-12): navy board + grid/light sweep, framed vertical clips beside the text,
yellow key words, ECG motif between sections, varied entrances. The paper / "explainer-video" look tried in v5 and in
`projects/hospital/test30/` was rejected: do not apply it. Use the skills only for craft inside our style (GSAP easing/timeline
correctness, timing numbers, `video_analyze` QA), never to change the look.

## Rendering on Modal (from this cloud container)
- `pip install 'modal[api-proxy-support]'` and `export SSL_CERT_FILE=/root/.ccr/ca-bundle.crt`.
- Hosts needed in the environment allowlist: `api.modal.com`, `input-plane.us-east.modal.com`, `duot2hadvvkdh.cloudfront.net`.
- Apps: `projects/stadium/modal/render_modal.py` (Chrome/WebGL + HyperFrames), `projects/stadium/modal/blender_modal.py` (Blender Cycles on L4). See `projects/stadium/README.md`.

## Company logos (agreed 2026-12)
The owner brings the logos himself.
- **Before starting the edit (montage) of any video**, give the owner a list of every logo the video needs:
  company/organisation name, where it appears (section + approx. timestamp) and the format wanted (SVG or transparent PNG).
- Then wait for the files; do not draw or AI-generate logos.
- Never alter a logo (colours, shape) and never imply sponsorship or endorsement; use it only to identify the company.
- Record each logo's source in the YouTube description credits (ask the owner where each came from).
- Fallback only if the owner asks: `tools/fetch_logo.py` (Wikimedia Commons PD logos, Simple Icons, TheSportsDB).

## Competitor lessons (2026-12)
Read `outputs/stadium/competitor_analysis.md` before planning a new video: hook rules, question roadmap,
named primary sources, "why" scenes, and the list of reusable editing components to build in our own style.

## AI images (agreed 2026-12)
Generate the illustrative images a video needs yourself with **MUSE Image** (`meta/muse-image` via OpenRouter):
`python3 tools/muse.py OUT.webp "prompt" [1792x1024]` (the proxy adds the key).
- Use them for scenes with no real photo available (generic places, people from behind/without identifiable faces, concepts).
- Never for real people's faces (minister, King, named persons) or for logos — those come from the owner.
- **Always pass `--ma`** for scenes in Morocco: people, places and objects must look like real, contemporary Morocco
  (Moroccan features and clothing, Arabic/French signage, local interiors and streets), never a tourist cliché.
- Fictional characters (e.g. a patient guiding the story) may show a face, but describe them identically in every prompt
  (age, clothes, colours) so they stay recognisable, and say on screen / in the description that they are illustrative.
- **No on-screen AI tags, source credits or channel logo / end card** (owner's choice, 2026-12). Instead, put every source,
  photo/video credit (incl. CC BY attribution) and the AI-illustration notice in the YouTube description,
  and tick "Altered or synthetic content" in YouTube Studio. Fictional characters still get «شخصية توضيحية» once on screen.
- List the AI images planned in the script, next to the logos list, before the edit.
- **Never AI for a real, named building or place** (the project itself, its facade/interior, a named foreign hospital, a real city aerial):
  use the owner's footage, official renders, or Wikimedia Commons photos with credit; if nothing real exists, use a motion graphic, not a fake image.
- An image must earn its place: it shows exactly what the sentence says. No filler images, no generic stock-like inserts.
- QA every AI image for stray elements (e.g. doctors in a street scene), duplicates and clashes with the real footage before the edit.

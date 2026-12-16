# Style guide taken from the reference video (Moroccan Darija infographic)

Analysis only. No content, images or text from the reference are reused.

## Measured
- 10:24 long, 720p, loudness -14.9 LUFS (same target as ours, -14).
- About one new scene every 10 s (median), with labels or overlays changing every 3–5 s inside a scene.
- Most scenes are **still AI images** with a slow push-in or pan, not AI video. Real motion comes from the graphics on top.
- Transitions: a fast **motion-blur whip** (horizontal smear of 4–6 frames, 0.2 s), sometimes a light flash. No slow crossfades.

## Recurring scene types
1. **"White gallery":** a bright futuristic white hall with olive-green accents and a soft floor reflection. The object sits on a low white plinth, with a dark **human silhouette** for scale. This is the channel's signature set and comes back all through the video.
2. **Tabletop model:** a miniature diorama (city, targets, chess-like pieces) on a round white table in the same hall, with glowing rings and labels on its parts.
3. **Dark chart board:** a flat charcoal background (#1E2228-ish) holding simple bar charts, trajectories (dotted line, aircraft icon, red target) and distance rulers.
4. **Flat map:** Morocco filled in one colour on a light or dark background, with a range ring and a short label.
5. **Cinematic real-look photo** (runway at sunset, radar at night), used for emotion and "real world" moments.
6. **Brand/vs card:** two logos side by side on dark cards with "VS".

## Labels
- One **top-centre tag**: dark (#14181E) box, bold white Arabic text, a thin gold or olive bar on one side. A tag is a short sentence of at most 6 words.
- A **bottom tag** in the same design for the second idea.
- A **big number card** (top corner): large gold number with a small caption under it ("130 / كلغ الوزن").
- **Callouts:** a thin circle around a part, with a short line to a small tag.
- **Measurement:** a thin ruler line with a number tag in the middle ("180 سم").
- Small channel logo in the top-left corner the whole time.

## Pacing rules to apply
- No graphic stays more than about 5 s without a change: a new tag, number, callout or camera move.
- Each scene says **one idea**, written in the top tag.
- Contrast between two looks: bright white gallery, and dark charcoal boards.

## Applied to the stadium video (أرشيبال colours)
- **Gallery:** white hall with **gold** accents instead of olive. The Hassan II stadium appears as a scale model on the plinth, with a silhouette for scale.
- **Comparisons:** models of other stadiums side by side on the plinth (Camp Nou, Rungrado…), and bars on a navy board.
- **Cost section:** banknotes on the plinth, then bars and numbers on the navy board.
- **Tags:** navy #0A1830 box, white text, gold #F5B800 side bar.
- **Big numbers:** gold.
- **Tools:**
  - HyperFrames (HTML + GSAP) for every graphic and transition.
  - Muse still images for the gallery and models, using our 3D stadium render as the shape reference.
  - Real Wikimedia photos for real places.

## Text effects (agreed with the owner, for every next video)
- Entrance: rise + fade or scale 90%→100% (~0.3 s), or word-by-word right-to-left. Exit: faster (~0.2 s), fade + slight blur.
- Numbers count up with a small pop; one key word per sentence goes yellow (#F5B800) or underlined when spoken.
- Max 2–3 effect types per video, one per role; synced to word timings; text readable ≥ 1.5 s.
- Arabic is split by words, never letters. Show a ~10 s test clip before applying to the whole video.

# Installed third-party skills (owner request, 2026-12)

| Skills | Source (commit) | License |
|---|---|---|
| gsap-core, gsap-timeline, gsap-plugins, gsap-performance, gsap-utils, gsap-scrolltrigger, gsap-react, gsap-frameworks | greensock/gsap-skills (aed9cfd) | MIT |
| animation-principles, motion-art-direction, explainer-video, animated-infographic, chart-animation, lower-thirds, javascript-animation, remotion-video, repo-launch-video, talking-head-b-roll | iart-ai/motion-skills (eaa7341) | MIT |
| impeccable | pbakaus/impeccable (476a2f7) | Apache-2.0 |
| video-perception (+ `.mcp.json` server `claude-video-vision@1.4.0`) | jordanrendric/claude-video-vision (4a4f990) | MIT |

claude-mem (thedotmack/claude-mem) is NOT installed: it stores memory in `~/.claude-mem`, which this cloud container
wipes after every session, and it turns on usage telemetry by default. Project memory lives in `CLAUDE.md` instead.
Update a skill by re-copying it from its repo at a newer commit and updating this table.

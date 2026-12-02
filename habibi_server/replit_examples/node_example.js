// Node.js (Express) — يعمل على Replit. ضع HABIBI_URL و HABIBI_API_KEY في Secrets.
// npm install express
const express = require("express");
const app = express();
app.use(express.json());

app.post("/api/tts", async (req, res) => {
  const { text, dialect = "MSA", voice = "karim", speed = 1.0 } = req.body;
  try {
    const r = await fetch(`${process.env.HABIBI_URL}/tts`, {
      method: "POST",
      headers: { "Content-Type": "application/json", "x-api-key": process.env.HABIBI_API_KEY },
      body: JSON.stringify({ text, dialect, voice, speed }),
    });
    if (!r.ok) return res.status(r.status).send(await r.text());
    res.set("Content-Type", "audio/wav");
    res.send(Buffer.from(await r.arrayBuffer()));
  } catch (e) {
    res.status(500).send("TTS server error: " + e.message);
  }
});

app.listen(3000, () => console.log("listening on 3000"));

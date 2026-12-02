# Python (Flask) — يعمل على Replit. ضع HABIBI_URL و HABIBI_API_KEY في Secrets.
# pip install flask requests
import os

import requests
from flask import Flask, Response, request

app = Flask(__name__)


@app.post("/api/tts")
def tts():
    data = request.get_json()
    r = requests.post(
        f"{os.environ['HABIBI_URL']}/tts",
        headers={"x-api-key": os.environ["HABIBI_API_KEY"]},
        json={
            "text": data["text"],
            "dialect": data.get("dialect", "MSA"),
            "voice": data.get("voice", "karim"),
            "speed": data.get("speed", 1.0),
        },
        timeout=300,
    )
    if not r.ok:
        return Response(r.text, status=r.status_code)
    return Response(r.content, mimetype="audio/wav")


if __name__ == "__main__":
    app.run(host="0.0.0.0", port=3000)

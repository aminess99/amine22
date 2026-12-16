#!/usr/bin/env python3
"""Fetch a company / club logo for a video, with its source and licence recorded.

    python3 -I tools/fetch_logo.py OUT_DIR "FIFA" "Royal Air Maroc" "team:Real Madrid" "team:Morocco"

Prefix a name with "team:" for sports clubs and national teams (checks TheSportsDB first).
Search order (first hit wins):
  1. Wikimedia Commons  - only files tagged PD-textlogo / PD-simple / PD-shape (public domain, simple logos)
  2. Simple Icons (npm) - CC0 one-colour SVG brand icons
  3. TheSportsDB        - club / national-team badges (fan-sourced PNG; the badge itself is the club's trademark)
Writes OUT_DIR/<slug>.<ext> and appends to OUT_DIR/credits.json. Logos stay trademarks:
use them only to identify the organisation, unaltered, without implying endorsement.
"""
import html
import json
import os
import re
import subprocess
import sys
import tarfile
import time
import urllib.error
import urllib.parse
import urllib.request

UA = {"User-Agent": "StadiumVideoLogoFetcher/0.2 (educational video project)"}
PD_TAGS = ("PD-textlogo", "PD-simple", "PD-shape")
CACHE = os.path.join(os.path.dirname(os.path.abspath(__file__)), ".cache")


def get(url, binary=False, tries=5):
    for k in range(tries):
        try:
            with urllib.request.urlopen(urllib.request.Request(url, headers=UA), timeout=30) as r:
                data = r.read()
            if not binary and data[:200].lstrip().lower().startswith(b"<!doctype html") and b"Wikimedia Error" in data[:2000]:
                raise urllib.error.HTTPError(url, 429, "wikimedia error page", None, None)
            return data if binary else data.decode("utf-8", "replace")
        except urllib.error.HTTPError as e:
            if e.code not in (429, 503) or k == tries - 1:
                raise
            time.sleep(4 * (k + 1))


def slug(s):
    return re.sub(r"[^a-z0-9]+", "_", s.lower()).strip("_")


def norm(s):
    return re.sub(r"[^a-z0-9]", "", s.lower())


# ---------------------------------------------------------------- 1. Wikimedia Commons
def commons(name):
    titles = []
    for k in range(3):  # a throttled search page comes back with no results: wait and retry
        h = get("https://commons.wikimedia.org/wiki/Special:Search?" +
                urllib.parse.urlencode({"search": f"{name} logo", "ns6": 1, "fulltext": 1}))
        titles = re.findall(r'<div class="mw-search-result-heading"><a href="/wiki/(File:[^"]+)"', h)
        if titles or "mw-search-nonefound" in h:
            break
        time.sleep(6 * (k + 1))
    key = norm(name)
    # prefer vector files whose name contains the organisation's name
    titles = [t for t in titles if key in norm(urllib.parse.unquote(t))]
    bad = ("old", "ancien", "crossed", "cup", "series", "_19", "_20", "+", "wordmark", "emblem", "motif")
    titles.sort(key=lambda t: ("logo" not in t.lower(), any(b in t.lower() for b in bad),
                               bool(re.search(r"\d", t)), not t.lower().endswith(".svg"), len(t)))
    for t in titles[:8]:
        time.sleep(2)
        page = get("https://commons.wikimedia.org/wiki/" + t)
        tags = [p for p in PD_TAGS if p in page]
        print(f"  commons: {urllib.parse.unquote(t)} -> {tags or 'not public-domain'}", file=sys.stderr)
        if not tags:
            continue
        m = re.search(r'https://upload\.wikimedia\.org/wikipedia/commons/(?!archive|thumb)[0-9a-f]/[0-9a-f]{2}/[^"]+?\.(?:svg|png)', page)
        if not m:
            continue
        return {"url": m.group(0), "page": "https://commons.wikimedia.org/wiki/" + t,
                "licence": tags[0] + " (public domain)", "source": "Wikimedia Commons",
                "file": urllib.parse.unquote(t[5:])}
    return None


# ---------------------------------------------------------------- 2. Simple Icons
def simple_icons(name):
    root = os.path.join(CACHE, "simple-icons")
    if not os.path.isdir(os.path.join(root, "package")):
        os.makedirs(root, exist_ok=True)
        tgz = subprocess.run(["npm", "pack", "simple-icons", "--silent"], cwd=root, capture_output=True, text=True).stdout.strip().splitlines()[-1]
        with tarfile.open(os.path.join(root, tgz)) as tf:
            tf.extractall(root, filter="data")
    icons = os.path.join(root, "package", "icons")
    f = os.path.join(icons, norm(name) + ".svg")
    if os.path.exists(f):
        return {"path": f, "licence": "CC0 1.0 (Simple Icons, one-colour)", "source": "Simple Icons",
                "page": f"https://simpleicons.org/?q={urllib.parse.quote(name)}", "file": os.path.basename(f)}
    return None


# ---------------------------------------------------------------- 3. TheSportsDB
def sportsdb(name):
    d = json.loads(get("https://www.thesportsdb.com/api/v1/json/123/searchteams.php?" + urllib.parse.urlencode({"t": name})))
    teams = [t for t in (d.get("teams") or []) if t.get("strBadge")]
    if not teams:
        return None
    teams.sort(key=lambda t: (t.get("strSport") != "Soccer", t.get("strGender") != "Male", norm(t["strTeam"]) != norm(name)))
    t = teams[0]
    return {"url": t["strBadge"], "page": f"https://www.thesportsdb.com/team/{t['idTeam']}", "file": t["strTeam"],
            "licence": "fan-sourced badge; trademark of " + t["strTeam"] + " (identification use only)", "source": "TheSportsDB"}


def fetch(name, out):
    team = name.startswith("team:")
    q = name[5:] if team else name
    order = [sportsdb, commons, simple_icons] if team else [commons, simple_icons, sportsdb]
    for fn in order:
        try:
            hit = fn(q)
        except Exception as e:  # one source failing must not stop the others
            print(f"  {fn.__name__}: {e}", file=sys.stderr)
            hit = None
        if not hit:
            continue
        ext = os.path.splitext(hit.get("url") or hit["path"])[1].split("?")[0] or ".png"
        dst = os.path.join(out, slug(q) + ext)
        try:
            if "path" in hit:
                data = open(hit["path"], "rb").read()
            else:
                try:
                    data = get(hit["url"], binary=True, tries=4)
                except urllib.error.HTTPError:
                    # Wikimedia throttles originals; its standard 1280px PNG thumbnail is allowed
                    m = re.match(r"(https://upload\.wikimedia\.org/wikipedia/commons/)([0-9a-f]/[0-9a-f]{2}/)(.+)$", hit["url"])
                    if not m:
                        raise
                    thumb = f"{m[1]}thumb/{m[2]}{m[3]}/1280px-{m[3]}" + (".png" if m[3].endswith(".svg") else "")
                    data = get(thumb, binary=True, tries=4)
                    hit["url"], ext = thumb, ".png"
                    dst = os.path.join(out, slug(q) + ext)
        except Exception as e:
            print(f"  {fn.__name__}: download failed for {hit.get('file')}: {e}", file=sys.stderr)
            continue
        open(dst, "wb").write(data)
        hit.update(name=q, saved=dst)
        hit.pop("path", None)
        return hit
    return {"name": q, "saved": None, "source": None,
            "note": "not found in Commons / Simple Icons / TheSportsDB - use the official press/brand page"}


def main():
    out, names = sys.argv[1], sys.argv[2:]
    os.makedirs(out, exist_ok=True)
    cred_path = os.path.join(out, "credits.json")
    credits = json.load(open(cred_path)) if os.path.exists(cred_path) else []
    for n in names:
        r = fetch(n, out)
        print(json.dumps(r, ensure_ascii=False))
        credits = [c for c in credits if c["name"] != r["name"]] + [r]
        time.sleep(2)
    json.dump(credits, open(cred_path, "w"), ensure_ascii=False, indent=1)


if __name__ == "__main__":
    main()

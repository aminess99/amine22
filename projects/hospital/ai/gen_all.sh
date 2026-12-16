cd "$(dirname "$0")"
python3 -c "import json;[print(k+'\t'+p) for k,p in json.load(open('prompts.json'))]" | while IFS=$'\t' read -r k p; do
  (python3 ../../../tools/muse.py "$k.webp" "$p" > "$k.log" 2>&1; echo "$k $(head -1 $k.log)") &
done; wait

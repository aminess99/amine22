#!/bin/bash
# Re-download all selected Mixkit SFX (full quality) into ./mixkit/
cd "$(dirname "$0")"; mkdir -p mixkit
while IFS=$'\t' read dir id name; do mkdir -p "mixkit/$dir"; n="${name%% *}"
  curl -sf -o "mixkit/$dir/${n}__mixkit-$id.wav" "https://assets.mixkit.co/active_storage/sfx/$id/$id.wav" \
  || curl -sf -o "mixkit/$dir/${n}__mixkit-$id.mp3" "https://assets.mixkit.co/active_storage/sfx/$id/$id.mp3"
done < list.tsv

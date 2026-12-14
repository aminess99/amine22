set -e
P="Photorealistic documentary photograph, natural light, realistic details, no text, no logos, no watermark."
g(){ [ -f "$1.webp" ] || python3 -I muse.py "$1.webp" "$2 $P"; }
g tbourida "Moroccan tbourida fantasia: a line of horsemen in white djellabas and turbans galloping side by side on a dusty field, raising long traditional muskets, ornate colorful saddles, spectators and tents in background, golden late afternoon sun, dust in the air, wide shot."
g a1_toll "A modern motorway toll plaza in Morocco with many lanes, cars passing, gantry canopy, flat landscape, clear blue sky, wide shot from the side of the road."
g a1_highway "A wide modern three-lane-each-way motorway in Morocco between Casablanca and Rabat, light traffic, green median, palm trees and fields on the sides, aerial drone view, sunny day."
g dirhams "Close-up of a pile of Moroccan dirham banknotes (generic, unreadable text), spread on a dark wooden table, shallow depth of field, soft side light."
g rungrado "Aerial view of a gigantic white stadium with a roof made of sixteen scalloped arches like flower petals, standing on an island in a wide river, a large city with apartment towers around, hazy day."
g stadium_amazon "Aerial view of a modern World Cup stadium surrounded by tropical rainforest city, large empty parking lots, few people, overcast humid sky, the stadium looking underused."
g stadium_brasilia "Wide view of a huge modern stadium with a ring of tall thin white columns around it, in a flat modernist capital city, empty esplanade with dry grass, almost nobody around, harsh midday sun."
g stadium_city "A large modern football stadium wrapped in a shiny metallic ribbon facade, in the middle of a dense European city at dusk, busy avenue in the foreground, street lights."

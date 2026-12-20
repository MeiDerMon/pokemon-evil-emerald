---
paths:
  - "data/maps/**"
  - "data/scripts/**"
  - "data/text/**"
  - "data/event_scripts.s"
---
# Maps, scripts and text
- Scripts use tabs and the macros in `asm/macros/event.inc`. Copy the pattern of a comparable vanilla event.
- Labels: `MapName_EventScript_X`, `MapName_Text_X`, `MapName_Movement_X`. Every path ends in `release`/`releaseall` and `end`.
- Text: `\n` second line, `\l` scroll, `\p` new box, `$` end. About 34 characters per line in the normal font. Only characters from
  `charmap.txt` (umlauts and ß exist, emoji and typographic dashes do not).
- `map.json` is also written by Porymap. Change only the fields you need and keep the formatting. Never edit `map.bin`, `border.bin`
  or metatiles by hand: describe the layout change for the owner to do in Porymap.
- A new flag or var replaces an unused one and gets a speaking name. Hidden objects need a `FLAG_HIDE_*` flag in `map.json`.
- Check softlocks: what if the player blacks out, runs, has a full party or only one Pokémon (every battle is a double)?

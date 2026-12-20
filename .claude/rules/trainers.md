---
paths:
  - "src/data/trainers.party"
  - "include/constants/opponents.h"
---
# Trainers
- For a new or reworked team use the `design-trainer` skill. `docs/evil_emerald/ENGINE_NOTES.md` explains the doubles AI.
- Always write `Double Battle: Yes`, `AI:`, `Level:` and the moves. `Ability:` must exist on that species.
- Showdown exports work, but add levels and remove EVs. One Pokémon with a `Tera Type`, at most one Mega Stone.
- New trainer: constant in `include/constants/opponents.h` before `TRAINERS_COUNT_EMERALD`, raise that count by one, and stay below
  `MAX_TRAINERS_COUNT_EMERALD` (857 of 864 used, so reuse an unused vanilla trainer when possible). Trainer flags are save data:
  never renumber existing trainers.
- Do not touch `trainers_frlg.party`, this ROM is Emerald only.

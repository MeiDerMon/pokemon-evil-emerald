---
paths:
  - "src/data/pokemon/**"
  - "src/data/moves_info.h"
  - "src/data/items.h"
  - "src/data/wild_encounters.json"
---
# Pokémon, moves, items, encounters
- Learnsets: only `level_up_learnsets/gen_9.h` is compiled (`P_LVL_UP_LEARNSETS`). The other generations stay at the upstream state. Entries must
  ascend by level (`dex.py check-learnsets`).
- Moves use upstream power and accuracy. Every deliberate change is listed in DESIGN.md. Protection moves have 1 PP. Before changing a move,
  check who learns it with `dex.py move X --learners`.
- A buff to a species or move also buffs bosses and wild Pokémon. Show `dex.py mon` before and after, and name who profits most.
- `all_learnables.json` and `teachable_learnsets.h` come from `tools/learnset_helpers`; extra TM or tutor moves go through the route
  described in `docs/tutorials/teachable_learnsets.md`.
- Encounters: 12 land slots weighted 20/20/10/10/10/10/5/5/4/4/1/1. Check a route with `dex.py route Route101`, and what the split
  offers with `dex.py roles --wild --level <cap>`.

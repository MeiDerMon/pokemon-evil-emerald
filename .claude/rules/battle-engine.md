---
paths:
  - "src/battle_*.c"
  - "data/battle_scripts_*.s"
  - "include/config/battle.h"
  - "include/config/ai.h"
  - "include/constants/battle_ai.h"
---
# Battle engine and AI
- This is where upstream changes most. Prefer, in this order: a config, a `gMovesInfo`/`gAbilitiesInfo` field, a composite AI flag,
  a dynamic AI function per fight (`docs/tutorials/ai_dynamic_functions.md`), and only then engine code.
- Think in four battlers: `BATTLE_PARTNER(battler)`, absent battlers, spread damage, both sides acting in the same turn, and a
  player with a single Pokémon.
- Every mechanic change gets a `DOUBLE_BATTLE_TEST`, every AI change an `AI_DOUBLE_BATTLE_TEST`, next to the related tests in
  `test/battle/`. Run the neighbouring tests too. Tests that fail because of this ROM's balance changes are reported, not deleted.
- Test a config dependency with `WITH_CONFIG` and facts about moves with `ASSUME`.

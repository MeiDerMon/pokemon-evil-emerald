---
paths:
  - "src/**/*.c"
  - "src/**/*.h"
  - "include/**/*.h"
---
# C code
- `docs/STYLEGUIDE.md` applies: 4 spaces, braces on their own line, `PascalCase` functions, `camelCase` variables,
  `gGlobal`, `sStatic`, `CAPS_CONSTANTS`, empty line after a block.
- Use `u32`/`s32` for locals and parameters, small types only in structs and saved data. Use the enums (`enum Move`,
  `enum Species`, `enum Ability`, `enum BattlerId`, `enum Type`) instead of `u16`.
- Use accessors (`GetMoveType`, `GetSpeciesBaseHP`, `GetMonData`) rather than the raw tables.
- Before writing a helper, search for one: `git grep -n` over `src/` and `include/`. In this code base it usually exists.
- A choice between two values of the same thing is data: extend the table or struct, do not add `if (species == ...)`.
- Text goes through `_("...")` or `COMPOUND_STRING("...")`. Check that every character is in `charmap.txt` and fits its window.
- Custom entries go to the end of their enum or table in the existing `Custom Changes` block, with the next free ID.
- New save data: first an unused flag or var. SaveBlock fields only after asking, because they break existing saves.
- Nuzlocke behaviour: `if (FlagGet(FLAG_NUZLOCKE))` around the smallest possible part, original path unchanged below it.

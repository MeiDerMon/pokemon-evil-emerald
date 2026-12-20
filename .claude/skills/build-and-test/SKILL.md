---
name: build-and-test
description: Build the Evil Emerald ROM, run battle engine tests, and fix build or linker errors. Use after code or data changes, when a build fails, or when a mechanic, damage number or AI decision must be proven.
---
# Build and test

1. **Data first (seconds).** `python3 tools/evil/dex.py check-trainers --changed` and, after learnset edits, `check-learnsets`.
2. **ROM.** `make -j$(nproc) -O all 2>&1 | tee /tmp/build.log | tail -15`. Cold: several minutes, so give it a long timeout or run it in
   the background. Then `grep -nE "error|warning:" /tmp/build.log` and compare the warnings with the files you touched.
3. **Engine tests.** `make check TESTS="Fake Out"` runs all tests whose name starts with that text. The first run compiles a second
   ROM. Writing tests: `docs/tutorials/how_to_testing_system.md`; copy the closest test from `test/battle/`.
4. **Report**: what you built, ROM and RAM usage if it moved, which tests ran, and what only a play session can show. For that, give
   the owner a short list: where to go, what to do, what should happen. The debug menu (hold R, press Start) warps, gives
   Pokémon and sets flags.

## Measuring with the engine
To prove a damage roll or an AI choice, write a temporary test, run it, report the result and delete it unless it guards a
mechanic of this ROM:

```c
AI_DOUBLE_BATTLE_TEST("Evil: Roxanne leads with Fake Out")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_DOUBLE_ELITE_TRAINER);
        PLAYER(SPECIES_MARSHTOMP) { Level(15); }
        PLAYER(SPECIES_KIRLIA) { Level(15); }
        OPPONENT(SPECIES_MAKUHITA) { Level(15); Moves(MOVE_FAKE_OUT, MOVE_ARM_THRUST); }
        OPPONENT(SPECIES_NOSEPASS) { Level(15); Moves(MOVE_ROCK_SLIDE); }
    } WHEN {
        TURN { EXPECT_MOVE(opponentLeft, MOVE_FAKE_OUT); }
    }
}
```

Traps of the test harness: test Pokémon have 0 IVs unless you set them (`SpAttackIV(31)`) **before** `Level()`, and `Nature()` does not change
stats. For damage checks set the stats explicitly, for example `SpAttack(45)`, with the values from `dex.py mon --level`. If one battler has an
explicit `Speed()`, all need one. Pick the roll with `MOVE(..., WITH_RNG(RNG_DAMAGE_MODIFIER, n))`, 0 is the highest and 15 the lowest.

## Frequent errors
- `mgba-rom-test: Permission denied` in `make check`: `chmod +x tools/mgba/mgba-rom-test`.
- Upstream tests that assume official data (for example the PP of protection moves) fail here by design. Compare with master before suspecting your change.
- `illegal ability` assert in game: `Ability:` in `trainers.party` does not exist on the species.
- `undefined reference`: missing prototype or `extern`, or a new script file not included in `data/event_scripts.s`.
- `No such file ... .4bpp`: the PNG is missing, not indexed, has more than 16 colours, or its dimensions are no multiple of 8.
- Section `.text`/`ewram` overflow: look at the memory table at the end of the build; big buffers belong on the heap.
- Strange errors after switching branches or updating: `make clean`, then build again before debugging anything.

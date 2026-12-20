# Engine notes for doubles

Checked in the source of expansion 1.16.2. Line numbers move, so search for the function names. Re-check after an update.

## What the trainer AI does differently in doubles

| Topic | Behaviour | Where | Consequence for trainers |
|---|---|---|---|
| `AI_FLAG_DOUBLE_BATTLE` | Added automatically when the trainer has any AI flag | `GetAiFlags`, `battle_ai_main.c` | Do not add it by hand. A trainer without flags does not score moves, so it plays close to random |
| Smart Tera | Returns early unless the field is 1v1 | `DecideTerastal`, `battle_ai_util.c` | `SMART_TERA` does nothing for most of the battle. The first Pokémon with a `Tera Type` that attacks uses Tera at once. Give a `Tera Type` to **one** Pokémon, normally the ace. Confirmed with a test |
| Smart replacements | `SMART_MON_CHOICES` is skipped; the older type and damage logic picks | `GetMostSuitableMonToSwitchInto`, `battle_ai_switch.c` | Do not count on clever revenge kills. Control the order with `ACE_POKEMON` / `DOUBLE_ACE_POKEMON`, or `SEQUENCE_SWITCHING` for a scripted order |
| Switching out on bad odds | Disabled | `ShouldSwitchIfHasBadOdds` | The AI mostly stays in. Teams must work without defensive switching |
| Switching when useless | Works with `SMART_SWITCHING`, if all moves are bad against **both** foes | `ShouldSwitchIfAllScoresBad` | Encore and immunities can still force the AI out |
| Protect | Scored in general logic, strongly penalised when repeated | `EFFECT_PROTECT` | With 1 PP per protection move it is a one-time event per Pokémon anyway |
| Target coordination | None in 1.16.2, added in 1.18 as `AI_DOUBLE_TARGET_COORDINATION` | `include/config/ai.h` upstream | Both AI Pokémon may hit the same target for an overkill |
| Trick Room, Tailwind | Scored; tuning in `include/config/ai.h` | `AI_DoubleBattle` | Usable as a boss plan. Test that the AI really clicks it |

`AI_FLAG_SMART_TERA` and the prediction flags still matter in the end game, when one Pokémon is left on each side.

Composite flags of this ROM (`include/constants/battle_ai.h`):
- `Double Trainer`: basic + HP aware + smart switching + ability prediction + assume STAB + smart Tera. For normal trainers.
- `Double Elite Trainer`: basic + omniscient + all prediction flags + smart switching and choices. For bosses.
  It already contains `Prediction`.

## trainers.party
- No `Level:` means Lv100. No `IVs:` means 31. No `Ability:` means the first slot. No moves means the last four level-up moves.
- An `Ability:` the species does not have stops the game with an assert. To use one, change the species in `species_info`.
- Moves are not checked for legality by the engine.
- `Double Battle: Yes` alone makes the fight a double, also with `trainerbattle_single`. `trainerbattle_double` additionally refuses
  to start if the player has only one usable Pokémon.
- More than 6 Pokémon plus `Party Size: 6` creates a random pool (`docs/tutorials/how_to_trainer_party_pool.md`). Good against
  rote memorisation, but every draw has to be fair.

## Limits
- Spread moves do 75 % only while more than one target is alive.
- ROM size: 26.5 of 32 MB used. EWRAM and IWRAM are at about 86 %, so avoid large static buffers.
- Trainers: 857 of 864 slots used. Raising `MAX_TRAINERS_COUNT_EMERALD` costs save space, so reuse unused vanilla trainers first.
- The relearner reads only the first 20 entries of a learnset (`MAX_LEVEL_UP_MOVES`).

## Measuring instead of guessing
`dex.py calc` is fast and matched the engine roll for roll in a spread, a rain and a single-target test, but it ignores abilities, items,
screens and terrain. If a number decides a design, let the engine compute it
with a test (`docs/tutorials/how_to_testing_system.md`, examples in `test/battle/ai/ai_doubles.c`). `AI_DOUBLE_BATTLE_TEST` also
shows which move and target the AI picks, for example `EXPECT_MOVE(opponentLeft, MOVE_TRICK_ROOM)`.

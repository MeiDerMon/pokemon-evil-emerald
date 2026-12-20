# Evil Emerald: design

Status legend: **Decided** by the owner, **In code** (found in the repo, treat as intended), **Proposed** (a suggestion, not a rule),
**Open** (ask the owner).

## Rules

| Topic | Rule | Status |
|---|---|---|
| Battles | All double battles, wild ones included | Decided |
| Wild encounters | The wild pair is the encounter: the player KOs one and may catch the other | Decided |
| Nuzlocke | Optional mode, chosen at New Game, enforced by the game (faints and encounters) | Decided |
| Difficulty | Run & Bun / Emerald Kaizo: most players wipe repeatedly, scouting and damage calcs are expected | Decided |
| Gimmicks | Mega Evolution and Terastallization only | Decided |
| Moves | Upstream power and accuracy. The earlier "100 accuracy, less power" pass is dropped | Decided, not built |
| Protection moves | 1 PP for all of them, Protect is in every level-up learnset at Lv12 | Decided, only Protect built |
| EVs | Player gains none (`EV_CAP_NO_GAIN`), trainers have none | In code |
| Level cap | Hard, Rare Candy respects it, bonus EXP below it | In code |
| Tera Orb | Always charged (`FLAG_ALWAYS_SET`) | In code |
| TMs, relearners | TMs reusable, egg/TM/tutor relearners on, HMs forgettable | In code |
| QoL items | Pocket Center, Pocket PC, G. Repel (from the first Pokémon Center), N. Candy, Status Powder, Evo. Booster | In code |
| Obedience, affection | Off | In code |

Level caps in `src/caps.c` (the first flag not yet set decides):

| Until | Cap | | Until | Cap |
|---|---|---|---|---|
| Rival, Route 103 | 8 | | Badge 6 | 33 |
| Badge 1 | 15 | | Badge 7 | 42 |
| Badge 3 (badge 2 has no own cap) | 24 | | Badge 8 | 46 |
| Badge 4 | 29 | | Champion | 58 |
| Badge 5 | 31 | | | |

## Fairness rules for this difficulty (Proposed)
Run & Bun is hard but respected because losses are explainable. For every boss:
1. It can be beaten with what is obtainable before the cap, by **at least two different** team plans. Prove it with `dex.py`.
2. Danger is visible: the player can learn the team before losing a run to it (NPC hint, Trainer dialogue, documentation).
3. No single unavoidable turn-1 loss. The player always has a lead that survives turn 1.
4. Difficulty comes from team synergy, not from levels above the cap, illegal moves or hidden information.
5. Each boss teaches or tests one doubles idea (spread pressure, speed control, redirection, weather, Trick Room ...).

## To do (decided, not in the code yet)
1. **Revert move power and accuracy** in `src/data/moves_info.h` to the values of the merged upstream version, keeping `B_UPDATED_MOVE_DATA`
   expressions. Keep only the PP changes. This also removes most of the merge conflicts in that file. Re-check trainer calcs afterwards.
2. **1 PP for every protection move**: Detect, King's Shield, Spiky Shield, Baneful Bunker, Obstruct, Silk Trap, Burning Bulwark.
   Max Guard is irrelevant without Dynamax. For Wide Guard and similar moves see open question 2.
3. **Wild doubles**: `WE_FLAG_FORCE_DOUBLE_WILD` (`include/config/wild_encounter.h`) set to `FLAG_ALWAYS_SET`. Poké Balls stay blocked while two wild
   Pokémon are alive (`GetBallThrowableState`, `src/item_use.c`), which is intended. Decide open question 1 first.
4. **Nuzlocke mode at New Game**, with the wild pair as the encounter of the map.

## Open questions
1. **First battles with one Pokémon.** 1 vs 2, a second starter, or a partner? `setwildbattle` with two species is documented as
   buggy when the player has only one Pokémon.
2. **Side-wide guards and Endure.** Do Wide Guard, Quick Guard, Mat Block, Crafty Shield and Endure count as protection moves? Proposed: keep
   Wide Guard and Quick Guard at normal PP, as they are the main answer to spread moves and priority and do not stop single-target attacks.
3. **Nuzlocke details**: dupes clause (what if one or both of the wild pair are dupes?), shiny clause, gifts and statics, what happens to the dead,
   Revives, whiteout = game over or back to the last save?
4. **Bag and battle style in trainer battles.** `B_VAR_NO_BAG_USE` is 0 and the default style is Shift. Run & Bun forbids items and
   forces Set. Same here, at least in Nuzlocke mode?
5. **Badge 2** has no cap of its own (24 covers badges 2 and 3). Deliberate?
6. **Regional dex**: which species are obtainable, and are legendaries allowed for the player or for bosses?

## Known issues (checked against the repo at commit 2c6ebc240c, expansion 1.16.2)
Remove an entry when it is fixed.

1. **Protect is out of order in about 1,450 level-up learnsets.** It was appended at the end of each table after higher levels.
   `GiveBoxMonInitialMoveset` and the level-up relearner (`GetRelearnerLevelUpMoves`) stop at the first move above the current
   level, so a Pokémon caught at Lv20 does not get it, cannot relearn it, and trainers with default moves never have it. A Pokémon
   that already has a Lv12 move is not offered it at Lv12 either. Fix: sort every table by level, and drop the second entry where
   the species already learned Protect. Check with `dex.py check-learnsets`.
2. **Nothing sets `FLAG_NUZLOCKE`**, and there is no encounter or permadeath logic. With the flag on, `HealBoxPokemon`
   (`src/pokemon.c`) skips every boxed Pokémon, including living ones, which then keep their damage.
3. **777 of 856 trainers are still single battles** (`dex.py check-trainers --summary`).
4. **`TRAINER_HOWDYGAUDI`** has no levels (so Lv100) and gives Swampert an ability it does not have, which triggers an engine
   assert. `LittlerootTown_EventScript_HowdyGaudi` starts `TRAINER_CYNTHIA_1` instead, and no map object uses that script.
5. **Test setup still active**: `InsideOfTruck/scripts.inc` sends a new game to the Pokémon League, and the League warps and Elite
   Four order are changed.
6. No script gives the player a Tera Orb, N. Candy, Status Powder or Evo. Booster.
7. **Upstream tests that fail by design**: for example five Protect tests, because they use Protect more than once per battle.
8. **Expansion is two minor versions behind.** A trial merge of 1.18.0 conflicted in only four files (`include/config/battle.h`,
   `include/config/item.h`, `src/data/moves_info.h`, `src/party_menu.c`). 1.18 adds target coordination for the doubles AI.

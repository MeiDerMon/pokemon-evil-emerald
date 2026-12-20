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
| Moves | Upstream power and accuracy (expansion 1.18.0). The earlier "100 accuracy, less power" pass is dropped | Decided, in code |
| Generation | `GEN_LATEST` stays `GEN_9`: no Pokémon Champions move data or mechanics (`GEN_CHAMPIONS`, offered since 1.17) | Decided, in code |
| Protection moves | 1 PP: Protect, Detect, Endure, King's Shield, Spiky Shield, Baneful Bunker, Obstruct, Silk Trap, Burning Bulwark. Wide Guard, Quick Guard, Mat Block and Crafty Shield keep their PP. Protect is in every level-up learnset at Lv12, or earlier where upstream has it | Decided, in code |
| EVs | Player gains none (`EV_CAP_NO_GAIN`), trainers have none | In code |
| Level cap | Hard, Rare Candy respects it, bonus EXP below it | In code |
| Tera Orb | Always charged (`FLAG_ALWAYS_SET`) | In code |
| TMs, relearners | TMs reusable, egg/TM/tutor relearners on, HMs forgettable | In code |
| QoL items | Pocket Center, Pocket PC, G. Repel (from the first Pokémon Center), N. Candy, Status Powder, Evo. Booster (no species uses it since Aron went back to upstream) | In code |
| Obedience, affection | Off | In code |
| Pokémon data | Species data (stats, types, abilities) matches upstream / the official games. Custom placeholders, such as the old Garchomp-Z and Lucario-Z abilities, are replaced by upstream values. Intended exceptions: Kakuna is named "Beedle"; Ralts and Kirlia are female only ("Ralts♀", "Kirlia♀") so the player cannot get Gallade | Decided, in code |
| Bag in trainer battles | Disabled, except Poké Balls. In code the whole Bag is locked (`B_VAR_NO_BAG_USE`), see To do | Decided |
| Critical Capture | Off (`B_CRITICAL_CAPTURE`) | Decided, in code |
| Tera Shards | Change the Tera Type of a party Pokémon (`ItemUseOutOfBattle_TeraShard`) | Decided, in code |
| Bag size | Items pocket holds 60 slots (`BAG_ITEMS_COUNT`). Changes the SaveBlock: older saves do not load | Decided, in code |
| Starters | The player picks a starter duo, not a single starter | Decided |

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
1. **Trainer calcs with current move data**: new and reworked teams are built with the current move data (upstream power and accuracy).
   Existing teams are not recalculated.
2. **Wild doubles**: `WE_FLAG_FORCE_DOUBLE_WILD` (`include/config/wild_encounter.h`) set to `FLAG_ALWAYS_SET`. Poké Balls stay blocked while two wild
   Pokémon are alive (`GetBallThrowableState`, `src/item_use.c`), which is intended. Needs the starter duo (item 4) first.
3. **Nuzlocke mode at New Game**, with the wild pair as the encounter of the map.
4. **Starter duo**: the player picks two starters instead of one, so the first double battles are 2 vs 2.
5. **Poké Balls in trainer battles**: the Bag is locked completely, but Poké Balls should stay usable (`IsAllowedToUseBag`, `src/battle_util.c`).
6. **`B_VAR_NO_BAG_USE` is set to the value 1 instead of a var ID.** It works only because `VarGet` returns ids below `VARS_START`
   unchanged; `VarSet` in `src/overworld.c` and the debug menu toggle do nothing. Rename a `VAR_UNUSED_*` and set it to `NO_BAG_AGAINST_TRAINER`.

## Open questions
2. **Nuzlocke details**: dupes clause (what if one or both of the wild pair are dupes?), shiny clause, gifts and statics, what happens to the dead,
   Revives, whiteout = game over or back to the last save?
3. **Battle style in trainer battles.** The default style is Shift. Run & Bun forces Set. Same here, at least in Nuzlocke mode?
   (The Bag part is decided, see Rules.)
4. **Badge 2** has no cap of its own (24 covers badges 2 and 3). Deliberate?
5. **Regional dex**: which species are obtainable, and are legendaries allowed for the player or for bosses?

## Known issues (checked against the repo at commit 2c6ebc240c, expansion 1.16.2)
Remove an entry when it is fixed.

1. **Nothing sets `FLAG_NUZLOCKE`**, and there is no encounter or permadeath logic. With the flag on, `HealBoxPokemon`
   (`src/pokemon.c`) skips every boxed Pokémon, including living ones, which then keep their damage.
2. **777 of 856 trainers are still single battles** (`dex.py check-trainers --summary`).
3. **`TRAINER_HOWDYGAUDI`** has no levels (so Lv100) and gives Swampert an ability it does not have, which triggers an engine
   assert. `LittlerootTown_EventScript_HowdyGaudi` starts `TRAINER_CYNTHIA_1` instead, and no map object uses that script.
4. **Test setup partly active**: the truck now drops a new game in Littleroot, but `InsideOfTruck/scripts.inc` still sets the respawn point
   to `HEAL_LOCATION_EVER_GRANDE_CITY_POKEMON_LEAGUE`, so a whiteout before the first heal sends the player to the League. The League
   warps and Elite Four order were changed for testing too (not re-checked).
5. No script gives the player a Tera Orb, N. Candy, Status Powder or Evo. Booster.
6. **Upstream tests that fail by design**: for example five Protect tests, because they use Protect more than once per battle.
7. **Rare Candy and Exp. Candies show the N Candy menu** ("Single Level / Level Cap"): `ItemUseCB_RareCandy` (`src/party_menu.c`)
   asks whenever `candyChoice` is -1, without checking for `EXP_N`. Found by reading the code, not in game.

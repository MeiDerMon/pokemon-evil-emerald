# Evil Emerald: design

Status legend: **Decided** by the owner, **In code** (found in the repo, treat as intended), **Proposed** (a suggestion, not a rule),
**Open** (ask the owner).

## Rules

| Topic | Rule | Status |
|---|---|---|
| Battles | All double battles, wild ones included | Decided |
| Wild encounters | The wild pair is the encounter: the player KOs one and may catch the other | Decided |
| Nuzlocke | Optional mode, enforced by the game (faints and encounters). Activated in Oldale Town, not at New Game. The choice is made once and is final | Decided |
| Difficulty | Run & Bun / Emerald Kaizo: most players wipe repeatedly, scouting and damage calcs are expected | Decided |
| Gimmicks | Mega Evolution and Terastallization only | Decided |
| Moves | Upstream power and accuracy (expansion 1.18.0). The earlier "100 accuracy, less power" pass is dropped | Decided, in code |
| Generation | `GEN_LATEST` stays `GEN_9`: no Pokémon Champions move data or mechanics (`GEN_CHAMPIONS`, offered since 1.17) | Decided, in code |
| Protection moves | 1 PP: Protect, Detect, Endure, King's Shield, Spiky Shield, Baneful Bunker, Obstruct, Silk Trap, Burning Bulwark. Wide Guard, Quick Guard, Mat Block and Crafty Shield keep their PP. Protect is in every level-up learnset at Lv12, or earlier where upstream has it | Decided, in code |
| EVs | Player gains none (`EV_CAP_NO_GAIN`), trainers have none | In code |
| IVs | Player IVs stay random. Trainer IVs depend on the trainer class (values: open question). Gym leaders always have 31 in every stat | Decided |
| Level cap | Hard, Rare Candy respects it, bonus EXP below it | In code |
| Level curve | The player reaches level cap 100 at the Elite Four. All milestone caps are redistributed (curve: open question) | Decided |
| Level scaling | Level evolutions and level-up moves are delayed in the same ratio by a conversion function in code: a level from the upstream data is mapped through the cap curve to the new level. `species_info` and `gen_9.h` keep upstream values, so expansion updates do not cause thousands of conflicts. Covers the relearner and the starting moves of wild Pokémon too | Decided |
| Tera Orb | Always charged (`FLAG_ALWAYS_SET`) | In code |
| TMs, relearners | TMs reusable, egg/TM/tutor relearners on, HMs forgettable | In code |
| QoL items | Pocket Center, Pocket PC, G. Repel (from the first Pokémon Center), N. Candy, Status Powder, Evo. Booster | In code |
| Evo. Booster | Evolves a Pokémon whatever its evolution condition. The player gets exactly 3 in the whole game, each from Cynthia. In code the item exists, but no species uses it | Decided |
| Obedience, affection | Off | In code |
| Pokémon data | Species data (stats, types, abilities) starts from upstream / the official games. Custom placeholders, such as the old Garchomp-Z and Lucario-Z abilities, are replaced by upstream values. Intended exceptions: Kakuna is named "Beedle"; Ralts and Kirlia are female only ("Ralts♀", "Kirlia♀") so the player cannot get Gallade. Planned exceptions (not in code): the redesign of weak Pokémon, weather abilities in the hidden slot, the new evolution methods (rows below) | Decided, in code |
| Species pool | Every species up to and including Gen 9 is available for team building and encounter design. Not every species has to appear in the game | Decided |
| Player move bans | The player cannot get status moves that raise the user's own stats (for example Swords Dance, Dragon Dance, Calm Mind, Shell Smash) or weather moves (Rain Dance, Sunny Day, Sandstorm, Snowscape, Hail). Allowed: attacks with a boost effect (Power-Up Punch, Flame Charge, Rapid Spin, Torch Song, Aqua Step), moves that only raise the partner's stats (Coaching), terrain moves, and field effects such as Tailwind and Trick Room. Trainers may use every move | Decided |
| Weather abilities | Abilities that set weather are in the hidden ability slot. If that slot is taken, it is decided per species which of the two stays there; the other is removed | Decided |
| Hidden abilities | The player has no access to hidden abilities. They are for trainers only | Decided |
| Legendaries | Legendaries with a weather ability are not obtainable for the player. Other legendaries can be | Decided |
| Weak Pokémon | Reworked on the basis of the Nuzlocke ranking: abilities, movesets, typing and base stats may change | Decided |
| Evolution methods | Level evolutions follow the level scaling. Item evolutions (stones etc.) stay item evolutions. Trade with an item (for example Metal Coat) becomes evolution by using the item. Every other condition (friendship, trade, time of day, location, special conditions) becomes a level evolution on the curve | Decided |
| Special evolutions | Wanted, listed under "Special evolutions" below | Decided |
| Bag in battle | Only Poké Balls, in every battle: the Bag is locked in trainer battles (`B_VAR_NO_BAG_USE`), and in wild battles only Poké Balls offer "Use" (`B_BAG_BALLS_ONLY`, `OpenContextMenu` in `src/item_menu.c`) | Decided, in code |
| Critical Capture | Off (`B_CRITICAL_CAPTURE`) | Decided, in code |
| Tera Shards | Change the Tera Type of a party Pokémon (`ItemUseOutOfBattle_TeraShard`) | Decided, in code |
| Bag size | Items pocket holds 60 slots (`BAG_ITEMS_COUNT`). Changes the SaveBlock: older saves do not load | Decided, in code |
| Starters | The player picks a starter duo, not a single starter: pairs that work together. The owner picks the pairs later | Decided |
| Poké Balls | 50 from the professor, 50 more when Nuzlocke mode is activated | Decided |
| Early game | Running Shoes right after setting the clock. After the battle against May in the south of Oldale Town the player gets the Pokédex and everything else at once, so they can go straight on to the west. The catching tutorial in Petalburg City is optional: the player can just walk on to the west | Decided |
| Encounters everywhere | New routes and locations are added (such as Littleroot Outcove). Every location without encounters, cities included, gets encounters | Decided |
| Static encounters | New routes and locations have a static encounter: a pair on the overworld, talking to it starts a double battle, one of the two can be caught. Statics have a gimmick, for example a strong held item. Listed under "Static encounters" below | Decided |
| Static vs. route | A static replaces the normal encounter of its location: the player chooses on purpose between the static and the wild Pokémon. Design rule: the static is stronger than the rest of the route, but not an obvious pick every run takes. Counterweights are, for example, weak early and strong only later, or a type the player often already has | Decided |
| Trainers | Every trainer is a mandatory battle: they block the path physically (map changes by the owner in Porymap). Every trainer gets a completely new team with gimmicks, themes and creative team building. Every gym leader has 6 Pokémon | Decided |
| Field items | Items found on the maps are replaced by useful held items (which ones: open question) | Decided |

Level caps currently in `src/caps.c` (the first flag not yet set decides). They will be replaced by the new curve up to 100:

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

## Static encounters
A static replaces the normal encounter of its location (see Rules). Add every new static here.

| Location | Pokémon (level) | Held item | Gimmick | Status |
|---|---|---|---|---|
| Littleroot Outcove | Treecko (5), Bulbasaur (5) | Sceptilite, Venusaurite | Mega Stone on a starter-like Pokémon (`LittlerootOutcove_Static`) | In code |
| Not placed yet | Gastly | Gengarite | Mega Stone | Decided idea |

## Special evolutions
Evolutions outside the normal methods. Add every new one here.

| From | To | Trigger | Details | Status |
|---|---|---|---|---|
| Mismagius | Flutter Mane | Booster Energy | Exactly 1 Booster Energy in the game. It is not used up by the evolution, can be held afterwards (Protosynthesis), but does not trigger another evolution | Decided |

## To do (decided, not in the code yet)
In this order. Each step names why it comes there.

H. **Level scaling.** Set the cap curve up to 100 and build the conversion function (level evolutions, level-up learnsets including the
   relearner and the starting moveset of wild Pokémon). First, because the ranking and every team depend on the levels.
A. **Nuzlocke ranking** in the context of these rules (doubles, no EVs, no setup or weather moves, no hidden abilities, new levels). Rates
   ability, moveset, typing and base stats. A file in `docs/evil_emerald/`, in stages, starting with the early-game candidates. Backed by
   `dex.py` data, not memory. Next, because the redesign and the starter pairs need it.
B. **Redesign of weak Pokémon** based on the ranking, including the hidden-slot decisions for weather abilities. Before the data pass, so
   that step C changes every species only once.
C. **Rules in the data**: weather abilities into the hidden slot; setup and weather moves out of every player source (level-up, TM, tutor,
   egg, relearner); hidden abilities locked for the player (check the Ability Patch); evolution methods changed (show the list of every
   affected species first); special evolutions and the Booster Energy. Present the full list of banned moves before changing data, with
   the grey zone (for example Howl, Acupressure, Gear Up, Magnetic Flux, Stockpile, Curse, Chilly Reception). Then teach `dex.py
   check-trainers` the same list, so that setup and weather moves on trainers are not warned about as "not learnable" once they leave the
   player's learnsets. Before content, because encounters and teams are built on this data.
D. **Early game**: Running Shoes, starter duo choice, Poké Balls, May and the Pokédex in Oldale, Nuzlocke activation, optional tutorial.
   For every skipped event, check that every flag later events need is still set (for example Wally). Trees in Littleroot Outcove without
   collision: the owner does this in Porymap. Before encounters, because wild doubles need the starter duo.
E. **Encounters**: wild doubles (`WE_FLAG_FORCE_DOUBLE_WILD` in `include/config/wild_encounter.h` set to `FLAG_ALWAYS_SET`; Poké Balls stay
   blocked while two wild Pokémon are alive, `GetBallThrowableState` in `src/item_use.c`, which is intended), Nuzlocke logic (wild pair as the
   encounter of the map), static encounters, encounters for new routes and every city. Wild levels in the tables must follow the new caps.
   After the early game and the data, because tables depend on both.
F. **Items**: field items replaced by held items, the 3 Evo. Boosters from Cynthia (and the item changed to work on any species), the
   Booster Energy placed. After encounters, because item placement follows the route design.
G. **Trainers**: all new, split by split, built with the current move data. Gym leaders with 6 Pokémon and 31 IVs, trainer IVs by class,
   mandatory battles. Last, because teams need the final levels, data and player options.

## Open questions
1. **Cap curve** (blocks H and A): milestone caps up to 100 at the Elite Four. Includes whether badge 2 gets a cap of its own (now 24 covers
   badges 2 and 3).
2. **Static vs. route encounter in Nuzlocke mode.** Owner's proposal: the first battle at the location decides; afterwards the other one can
   no longer be caught. The static can still be fought, but balls do not work. A failed catch also uses up the encounter.
3. **Starter duo**: how many pairs, and does the pair count as the first encounter? How are duplicates with statics (Treecko, Bulbasaur)
   avoided: dupes clause or design? (The owner picks the pairs later.)
4. **Booster Energy**: at which point in the game?
5. **Field items**: which are replaced? All consumables, or do TMs, berries and key items stay?
6. **Trainer IVs**: which values for which trainer class?
7. **Nuzlocke details**: dupes clause (what if one or both of the wild pair are dupes?), shiny clause, gifts, what happens to the dead, Revives,
   whiteout = game over or back to the last save?
8. **Battle style in trainer battles.** The default style is Shift. Run & Bun forces Set. Same here, at least in Nuzlocke mode?
   (The Bag part is decided, see Rules.)
9. **Weather through Mega Evolution**: Charizard-Mega-Y (Drought), Tyranitar-Mega (Sand Stream) and Abomasnow-Mega (Snow Warning) get a
   weather ability whatever their base ability. Should the player get these Mega Stones?

## Known issues (checked against the repo at commit 2c6ebc240c, expansion 1.16.2)
Remove an entry when it is fixed.

1. **Nothing sets `FLAG_NUZLOCKE`** (to be activated in Oldale Town, To do D), and there is no encounter or permadeath logic. With the flag on, `HealBoxPokemon`
   (`src/pokemon.c`) skips every boxed Pokémon, including living ones, which then keep their damage.
2. **777 of 856 trainers are still single battles** (`dex.py check-trainers --summary`).
3. **`TRAINER_HOWDYGAUDI`** has no levels (so Lv100) and gives Swampert an ability it does not have, which triggers an engine
   assert. `LittlerootTown_EventScript_HowdyGaudi` starts `TRAINER_CYNTHIA_1` instead, and no map object uses that script.
4. **League test setup**: the League warps and Elite Four order were changed for testing (not re-checked). The truck is back to
   upstream (Littleroot, respawn in the player's house).
5. No script gives the player a Tera Orb, N. Candy, Status Powder or Evo. Booster.
6. **Upstream tests that fail by design**: for example five Protect tests, because they use Protect more than once per battle.
7. **Rare Candy and Exp. Candies show the N Candy menu** ("Single Level / Level Cap"): `ItemUseCB_RareCandy` (`src/party_menu.c`)
   asks whenever `candyChoice` is -1, without checking for `EXP_N`. Found by reading the code, not in game.

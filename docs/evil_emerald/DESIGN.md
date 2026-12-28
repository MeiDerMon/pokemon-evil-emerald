# Evil Emerald: design

Status legend: **Decided** by the owner, **In code** (found in the repo, treat as intended), **Proposed** (a suggestion, not a rule),
**Open** (ask the owner).

## Rules

| Topic | Rule | Status |
|---|---|---|
| Battles | All double battles, wild ones included. Two exceptions: the statics Gastly in Petalburg Canopy and Heatran in Rusturf Ravine | Decided |
| Wild encounters | The wild pair is the encounter: the player KOs one and may catch the other. Grass, surfing, fishing, Rock Smash, Sweet Scent and mass outbreaks always roll two Pokémon from the same table (`WE_DOUBLE_WILD_CHANCE` 100 in `include/config/wild_encounter.h`). Not `WE_FLAG_FORCE_DOUBLE_WILD` = `FLAG_ALWAYS_SET`: a whiteout clears that flag (`Overworld_ResetBattleFlagsAndVars`, `src/overworld.c`). Poké Balls stay blocked while both are alive (`GetBallThrowableState`, `src/item_use.c`). With only one usable Pokémon the player fights 1 vs 2 (`WE_DOUBLE_WILD_REQUIRE_2_MONS` stays FALSE), so nobody can skip the pair by carrying one Pokémon. Still single: the Safari Zone, roamers, scripted statics, Battle Pike and Battle Pyramid | Decided, in code |
| Nuzlocke | Optional mode, enforced by the game (faints and encounters). Activated in Oldale Town, not at New Game. The choice is made once and is final. Dupes clause per evolution line, for both Pokémon of the wild pair. Regional forms are separate Pokémon, not dupes of the original, unless the original can become them (section "Regional stones"). Shiny clause on. Fainted Pokémon go to a graveyard box. No Revives. Whiteout means game over, and the save stays locked | Decided, in code |
| Nuzlocke activation | An NPC next to the sign in Oldale Town (`OldaleTown_EventScript_NuzlockeMan`) sets `FLAG_NUZLOCKE`. He checks first whether the player has kept to the rules since New Game. Broken by: a second catch at a location, a Pokémon that battles again after it fainted (healing alone is fine, the Pokémon Center heals the whole party), a whiteout. Locations with a wild battle before the activation count as used. On activation he gives the N. Candy, the G. Repel (unless the first Pokémon Center already did), 50 Poké Balls and 99 each of the Cheri, Chesto, Pecha, Rawst, Aspear, Leppa, Oran and Persim Berry. If the check fails, he names the reason and the mode stays off: a Nuzlocke then needs a new game. Players who decline get nothing from him (the G. Repel still comes from the first Pokémon Center) | Decided, in code |
| Nuzlocke tracking | Runs from New Game on in every save and changes no gameplay (`src/nuzlocke.c`). A location is a map section, so all floors of a cave are one location. A wild battle uses up its location however it ends, unless every wild Pokémon is a dupe or shiny. Dupes go by the Pokédex: any stage of the line caught before, starters included. Regional forms share the Pokédex entry of the original, so their lines and the matching original lines have a bit each (`sFormLines`). A form that only evolves from an original Pokémon, such as Alolan Raichu, belongs to its line, and so does one that a regional stone makes from an unevolved original, such as Galarian Corsola (`GetFirstStage`). Shiny catches never count. A fainted Pokémon keeps a mark (`MON_DATA_NUZLOCKE_FAINTED`) for the later graveyard. The battle that saves Birch does not count. Saves from before this feature cannot activate the mode | In code |
| Nuzlocke enforcement | Only while `FLAG_NUZLOCKE` is set. Balls are blocked at used locations and on dupes, with a message that names the reason (`GetNuzlockeBallThrowableState`, `src/nuzlocke.c`; Safari Balls too), shinies stay catchable. As soon as the player gets control back after a battle, Pokémon with the fainted mark move to the last box, which is renamed "GRAVES", and their held items go to the Bag (`TryUpdateNuzlockeGraveyard`). A Pokémon that fainted before the vow goes there as soon as the vow is taken. The mark, not the box, makes a Pokémon dead: in the PC it only offers Summary and Release, and items can be taken from it but not given. If the graveyard is full, the next lower box with space is used, and the Pokémon moves on to the graveyard once a slot is free there. If the Bag is full, the dead Pokémon keeps its item and cannot be released until the item is taken in the PC. Mail goes to the PC's mailbox with its message. Living Pokémon that are already in the last box stay there and stay usable; the current box is set to Box 1 if it was the graveyard, so that catches do not land there. A battle won with no living party Pokémon left (next to a partner Trainer) is not a whiteout: the first living boxed Pokémon joins the party. Healing and Revives skip dead Pokémon. Revival Blessing still revives for the rest of the battle, afterwards the Pokémon goes to the graveyard. On a whiteout the game saves itself, shows a game over message and resets; the main menu then only offers New Game. A run that was never saved is not saved, so it cannot overwrite another run's save file | In code |
| Difficulty | Run & Bun / Emerald Kaizo: most players wipe repeatedly, scouting and damage calcs are expected | Decided |
| Gimmicks | Mega Evolution and Terastallization only | Decided |
| Gimmick unlocks | The player gets the Mega Ring after Flannery (Flannery already Mega Evolves in her battle) and the Tera Orb after Winona (Winona already uses Tera). From Norman on, gym leaders have 2 gimmick uses per battle: 2 Megas, 1 Mega and 1 Tera, or 2 Teras, and a Mega Evolved Pokémon may also Terastallize. Norman uses no Tera yet. The player gets 2 uses per battle after Norman. Needs code: the engine allows one Mega and one Tera per trainer per battle, and blocks Tera on a Mega (`CanMegaEvolve` in `src/battle_util.c`, `CanTerastallize` in `src/battle_terastal.c`) | Decided |
| Moves | Upstream power and accuracy (expansion 1.18.0). The earlier "100 accuracy, less power" pass is dropped | Decided, in code |
| Generation | `GEN_LATEST` stays `GEN_9`: no Pokémon Champions move data or mechanics (`GEN_CHAMPIONS`, offered since 1.17) | Decided, in code |
| Protection moves | 1 PP: Protect, Detect, Endure, King's Shield, Spiky Shield, Baneful Bunker, Obstruct, Silk Trap, Burning Bulwark. Wide Guard, Quick Guard, Mat Block and Crafty Shield keep their PP. Protect is in every level-up learnset at Lv12 (Lv14 after level scaling), or earlier where upstream has it | Decided, in code |
| EVs | Player gains none (`EV_CAP_NO_GAIN`), trainers have none | In code |
| IVs | Player IVs stay random. Trainer IVs by class: early route trainers 10, later route trainers 20, rivals, admins and mini bosses 25, gym leaders, Cynthia, Elite Four and Champion 31 in every stat. Exception: optimized IVs, such as 0 Attack on a special attacker, are allowed | Decided |
| Trainer levels | Every trainer's Pokémon are at the level cap that applies when the battle is fought, so every battle is a challenge. Never above the cap | Decided |
| Trainer aces | A trainer's ace is symbolic only. No trainer uses the `Ace Pokemon` or `Double Ace Pokemon` AI flag, so the ace may come out before the last slot | Decided |
| Level cap | Hard, Rare Candy respects it, bonus EXP below it. On a Pokémon at the cap, Rare Candy and N. Candy start a pending level evolution instead (the N. Candy is not used up) | In code |
| Level curve | The player reaches level cap 100 at the Elite Four. Curve A (table below): the early caps stay, so the player keeps unevolved Pokémon longer. Badge 3 to 4 is the long stretch (most content), badge 4 to 5 the short one. Story boss battles between badges are milestones with their own cap. The cap is the one after the last milestone beaten, so a skipped milestone never holds it down | Decided, in code |
| Level scaling | Level evolutions and level-up moves are delayed in the same ratio by a conversion function in code: a level from the upstream data is mapped through the cap curve to the new level. `species_info` and `gen_9.h` keep upstream values, so expansion updates do not cause thousands of conflicts. Covers the relearner and the starting moves of wild Pokémon too. The early game is shifted by one gym, so starters do not evolve before badge 2. Anchors and examples below the cap table (`GetScaledLevel`, `src/caps.c`, config `B_LEVEL_SCALING`) | Decided, in code |
| Tera Orb | Always charged (`FLAG_ALWAYS_SET`) | In code |
| TMs, relearners | TMs reusable, egg/TM/tutor relearners on, HMs forgettable. The level-up relearner also offers the pre-evolutions' moves up to the current level (`P_PRE_EVO_MOVES` set to TRUE in this fork, upstream FALSE): a Lv70 Gardevoir can relearn Psychic, which Ralts learns at Lv39 after scaling | In code |
| QoL items | Pocket Center, Pocket PC, G. Repel (from the first Pokémon Center), N. Candy, Status Powder, Evo. Booster | In code |
| Evo. Booster | Evolves a Pokémon whatever its evolution condition. The player gets exactly 3 in the whole game, each from Cynthia. In code the item exists, but no species uses it | Decided |
| Obedience, affection | Off | In code |
| Pokémon data | Species data (stats, types, abilities) starts from upstream / the official games. Custom placeholders, such as the old Garchomp-Z and Lucario-Z abilities, are replaced by upstream values. Intended exceptions: Kakuna is named "Beedle"; Ralts and Kirlia are female only ("Ralts♀", "Kirlia♀") so the player cannot get Gallade. Shellos (both forms) is Water/Ground, like Gastrodon. The six starter lines have their own stats, abilities and evolution levels (section "Starter duos"). Weather abilities are in the hidden slot (row below). Redesigned weak Pokémon are listed in the section "Redesigned Pokémon". Planned exception (not in code): the new evolution methods (row below) | Decided, in code |
| Species pool | Every species up to and including Gen 9 is available for team building and encounter design. Not every species has to appear in the game | Decided |
| Player move bans | The player cannot get status moves that raise the user's own stats (for example Swords Dance, Dragon Dance, Calm Mind, Shell Smash) or weather moves (Rain Dance, Sunny Day, Sandstorm, Snowscape, Hail). Allowed: attacks with a boost effect (Power-Up Punch, Flame Charge, Rapid Spin, Torch Song, Aqua Step), moves that only raise the partner's stats (Coaching), terrain moves, and field effects such as Tailwind and Trick Room. Trainers may use every move. Grey zone, decided: Howl, Curse (also for Ghost types), Acupressure, Gear Up, Magnetic Flux and Focus Energy are banned too; Laser Focus, Rototiller, Flower Shield, Psych Up and the swap/split moves (Power Trick, Heart Swap ...) stay allowed. Smeargle stays obtainable, but Sketch fails on a banned move on the player's side. Code: a runtime filter, `IsMoveBannedForPlayer` in `src/pokemon.c` holds the list (`dex.py` reads it and marks the moves "trainer only"); the upstream learnsets stay unchanged. It covers level-up (battle, evolution, daycare), the starting moveset of wild, static, gift, traded and egg Pokémon, TMs and tutors (`CanLearnTeachableMove`), the level-up and egg relearners, and Sketch. Trainer Pokémon without listed moves still get their upstream level-up moves (`GiveMonTrainerInitialMoveset`). Pokémon in old saves that already know a banned move keep it | Decided, in code |
| Weather abilities | Abilities that set weather (Sand Spit included) are in the hidden ability slot. The ability that held the hidden slot moves into the normal slot the weather ability left: Pelipper (Keen Eye / Rain Dish), Torkoal (White Smoke / Shell Armor), Tyranitar (Unnerve), Hippopotas and Hippowdon (Sand Force), Gigalith (Sturdy / Sand Force), Snover and Abomasnow (Soundproof), Vanilluxe (Ice Body / Weak Armor), Silicobra and Sandaconda (Shed Skin / Sand Veil). Mega Evolutions with a weather ability get another ability, and the weather ability moves to the base form's hidden slot: Charizard is Blaze / Solar Power / hidden Drought, Froslass Snow Cloak / Cursed Body / hidden Snow Warning. Charizard-Mega-Y has Sheer Force, Tyranitar-Mega Solid Rock, Abomasnow-Mega Thick Fat, Froslass-Mega Ice Scales. Already hidden in upstream: Politoed, Vulpix, Ninetales (both forms), Amaura, Aurorus. Not needed for legendaries, which the player cannot get (Kyogre, Groudon, their Primals, Rayquaza-Mega, Koraidon keep upstream abilities). Solar Power and Cursed Body for the player may be adjusted later if they are too weak | Decided, in code |
| Hidden abilities | The player has no access to hidden abilities. They are for trainers only. No code needed: the Ability Patch is on no map and in no shop, DexNav is off, no gift or trade sets the hidden slot, and the daycare only passes on a hidden ability a parent already has. Never give the player an Ability Patch. The Ability Capsule (switches between the two normal slots) is allowed | Decided, in code |
| Legendaries | Legendaries with a weather ability are not obtainable for the player. Other legendaries can be | Decided |
| Weak Pokémon | Reworked on the basis of the Nuzlocke ranking: abilities, movesets, typing and base stats may change. Done so far: the lines available before Roxanne (section "Redesigned Pokémon") | Decided |
| Evolution methods | Level evolutions follow the level scaling. Item evolutions (stones etc.) stay item evolutions (exception: Sunkern, see "Redesigned Pokémon"). Trade with an item (for example Metal Coat) becomes evolution by using the item. Every other condition (friendship, trade, time of day, location, special conditions) becomes a level evolution on the curve. Exception: evolutions into a regional form need a regional stone (section "Regional stones") | Decided |
| Special evolutions | Wanted, listed under "Special evolutions" below | Decided |
| Bag in battle | Only Poké Balls, in every battle: the Bag is locked in trainer battles (`B_VAR_NO_BAG_USE`), and in wild battles only Poké Balls offer "Use" (`B_BAG_BALLS_ONLY`, `OpenContextMenu` in `src/item_menu.c`) | Decided, in code |
| Battle style | Set is forced for everyone, with or without Nuzlocke mode (`ClearSetBScriptingStruct`, `src/battle_main.c`). The options menu has no BATTLE STYLE row, and the style stored in a save is ignored. Only single trainer battles are affected: the Shift prompt never appears in double battles | Decided, in code |
| Critical Capture | Off (`B_CRITICAL_CAPTURE`) | Decided, in code |
| Tera Shards | Change the Tera Type of a party Pokémon (`ItemUseOutOfBattle_TeraShard`) | Decided, in code |
| Bag size | Items pocket holds 60 slots (`BAG_ITEMS_COUNT`). Changes the SaveBlock: older saves do not load | Decided, in code |
| Starters | The player picks one of 3 starter duos, pairs that work together. The pair does not count as an encounter. No starter from the Treecko or Bulbasaur lines (Littleroot Outcove static). Pairs: Aron + Bellsprout, Weedle + Mareep, Ralts + Starly (section "Starter duos") | Decided, in code |
| Poké Balls | 50 from the professor, 50 more when Nuzlocke mode is activated | Decided, in code |
| Early game | Running Shoes right after setting the clock. The first rival battle is on Route 103. After it the player gets the Pokédex and everything else at once from the rival, so they can go straight on to the west. The catching tutorial in Petalburg City is optional: the player can just walk on to the west. It starts by talking to Norman and is closed from the first badge on (`RustboroCity_Gym_EventScript_SkipWallyTutorial` then sets the state it would have left) | Decided, in code |
| Old Rod | A fisherman on the west shore of Route 103 gives it, reachable without Surf. The one in Dewford Town only gives it if the player does not have it yet (`FLAG_RECEIVED_OLD_ROD`) | Decided, in code |
| Encounters everywhere | New routes and locations are added (such as Littleroot Outcove). Every location without encounters, cities included, gets encounters | Decided |
| Static encounters | New routes and locations have a static encounter: a pair on the overworld, talking to it starts a double battle, one of the two can be caught. The only exceptions are Gastly in Petalburg Canopy and Heatran in Rusturf Ravine, which stand alone and are single battles. Statics have a gimmick, for example a strong held item. Listed under "Static encounters" below | Decided |
| Static vs. route | A static replaces the normal encounter of its location: the player chooses on purpose between the static and the wild Pokémon. In Nuzlocke mode the first battle at the location decides: afterwards the other one cannot be caught. The static can still be fought, but balls no longer work. A failed catch or fleeing from the static also uses up the encounter. Design rule: the static is stronger than the rest of the route, but not an obvious pick every run takes. Counterweights are, for example, weak early and strong only later, or a type the player often already has | Decided |
| Trainers | Every trainer is a mandatory battle: they block the path physically (map changes by the owner in Porymap). Story battles that can be declined today become mandatory too (rival on Route 104, Wally in Mauville, rival in Lilycove). Every trainer gets a completely new team with gimmicks, themes and creative team building. Every gym leader has 6 Pokémon | Decided |
| Field items | Consumable items found on the maps are replaced by useful held items. TMs, berries and key items stay. The TMs that only held banned moves teach doubles moves instead, at the same item ID and spot: TM04 Trick Room (Tate & Liza), TM07 Icy Wind, TM08 Snarl (Brawly), TM11 Heat Wave, TM18 Helping Hand, TM32 Electroweb, TM37 Bulldoze (`include/constants/tms_hms.h`). Icy Wind is also still a one-time tutor | Decided, TMs in code |
| HM disks | The player needs no Pokémon that knows a field move. Each HM has a key item disk that summons a fixed Pokémon to use the move: Cut Shiftry, Rock Smash Lucario, Strength Hariyama, Flash Jirachi, Surf Wailord, Waterfall Milotic, Dive Relicanth, Fly Altaria. The disk and the HM item are given together, where the HM is given today, and the badge requirements stay. The HM moves stay learnable from the reusable HM items and can be forgotten. If a party Pokémon knows the move, it is shown instead of the disk Pokémon. Surf and Fly keep the generic surf blob and bird in the overworld. Disks work in Nuzlocke mode too: the summoned Pokémon is no encounter and no party member. The owner draws the disk item icons | Decided |

Level caps (curve A, in code: `sLevelCapFlagMap` in `src/caps.c`). Milestones of battles that do not exist yet are added in their sprint.

| Until | Cap | Flag |
|---|---|---|
| Rival, Route 103 | 8 | `FLAG_DEFEATED_RIVAL_ROUTE103` |
| Badge 1 / 2 / 3 | 15 / 19 / 24 | `FLAG_BADGE01_GET` ... |
| Maxie, Mt. Chimney | 33 | `FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY` |
| Badge 4 | 36 | |
| Badge 5 | 43 | |
| Shelly, Weather Institute | 48 | trainer flag `TRAINER_SHELLY_WEATHER_INSTITUTE` |
| Rival, Route 119 | 52 | `FLAG_RECEIVED_HM_FLY` (set right after the battle) |
| Badge 6 | 57 | |
| Maxie, Magma Hideout | 64 | trainer flag `TRAINER_MAXIE_MAGMA_HIDEOUT` |
| Matt, Aqua Hideout | 67 | trainer flag `TRAINER_MATT` |
| Badge 7 | 71 | |
| Space Center | 77 | `FLAG_DEFEATED_MAGMA_SPACE_CENTER` |
| Archie, Seafloor Cavern | 81 | trainer flag `TRAINER_ARCHIE` |
| Badge 8 | 86 | |
| Wally, Victory Road | 93 | `FLAG_DEFEATED_WALLY_VICTORY_ROAD` |
| Elite Four, Champion | 100 | `FLAG_IS_CHAMPION` |

No own cap: battles directly before a gym (Cynthia 1, Wally in Mauville) and small steps (Steven in Granite Cave). Planned: Cynthia 2
in Fallarbor (about 28). The rival in Lilycove gets a cap once the battle is mandatory.

Level scaling (`GetScaledLevel`): an upstream level is mapped piecewise linearly between these anchors, which pair the vanilla level of
a story point with its new level. Up to badge 4 the anchors are shifted by one gym, so what happened between Roxanne and Brawly in
vanilla now happens between Brawly and Wattson.

| Upstream | 1 | 8 | 15 | 19 | 24 | 29 | 42 | 46 | 58 | 100 |
|---|---|---|---|---|---|---|---|---|---|---|
| New | 1 | 8 | 19 | 24 | 30 | 36 | 71 | 86 | 96 | 100 |

Examples: Protect 12 to 14, Grovyle and other Lv16 evolutions 20, Kirlia 25, Gardevoir 39, Sceptile, Blaziken and Swampert 55,
Psychic (Gardevoir) 71, Metagross 82, Garchomp 88, Tyranitar 94, Volcarona 96, Hydreigon 97. `dex.py` reads the same table and
shows the new levels.

## Game structure (Decided unless marked)

### Gyms
Gym leaders use Evo. Boosters too, so their Pokémon can be evolved earlier than the level allows (for example Roxanne's Gliscor).
Field effects last the whole battle, for the gym trainers as well. The player may overwrite a permanent terrain with their own terrain
move. Sand Veil and Snow Cloak are allowed on trainers in permanent sand or snow, but used sparingly (stated by the owner for Roxanne; the other gyms are assumed the same
until confirmed). Most are a per-trainer `Starting Status:` in `trainers.party` (`STARTING_STATUS_*`, `include/constants/battle.h`).

Roxanne's team is in code (Shellos, Numel, Toedscool, Rhyhorn, Sandygast, Gliscor as her symbolic ace, all Lv15, permanent Sandstorm). Several of her
moves are not learnable at Lv15 in this ROM (for example Mud Shot on Toedscool, U-turn on Gliscor): intended, `check-trainers` warns
about them. Her gym trainers get the Sandstorm with their new teams.

| Badge | Leader | Type | Field effect | Engine |
|---|---|---|---|---|
| 1 | Roxanne | Ground (was Rock) | Sandstorm | `STARTING_STATUS_WEATHER_SANDSTORM` |
| 2 | Brawly | Dark (was Fighting) | none | |
| 3 | Wattson | Electric | Electric Terrain | `STARTING_STATUS_ELECTRIC_TERRAIN` |
| 4 | Flannery | Fire | Sun | `STARTING_STATUS_WEATHER_SUN` |
| 5 | Norman | Normal | none | |
| 6 | Winona | Flying | Delta Stream (strong winds) | No starting status for strong winds: needs code |
| 7 | Tate & Liza | Psychic | Psychic Terrain | `STARTING_STATUS_PSYCHIC_TERRAIN` |
| 8 | Juan | Water | Rain | `STARTING_STATUS_WEATHER_RAIN` |

### Starter duos
Anchors are Aron, Weedle and Ralts, each with a partner that covers its weaknesses. Partners are neither official starters nor
pseudo-legendaries. All six lines have 3 stages and a Mega.
- Anchor triangle: Weedle beats Aron (Fighting), Aron beats Ralts (Steel), Ralts beats Weedle (Fairy).
- Partner triangle, reversed: Starly beats Bellsprout (Flying), Mareep beats Starly (Electric), Bellsprout only resists Mareep.
- Stats follow a starter line (about 310 / 405 / 530, Mega 630). The Aron line keeps upstream stats, Mega Beedrill has 600.
- Evolution at 16 and 36 in the data, like the Hoenn starters, which is 20 and 55 in game. No stone for Victreebel.
- The Weedle line is Bug/Fighting with its own learnset. The other lines keep the upstream learnsets.
- One fixed ability per stage (second slot empty), so the player never gets a random one. Hidden abilities stay upstream, for trainers.
  These changes also apply to trainers and wild Pokémon of the same species.
- The player gets both Pokémon at level 5 and uses them at once: the battle to save Birch is a double battle against two
  different Pokémon from Route 101 at level 2, the same two that chase him on the overworld. Pawmi and Shinx for now, the pair is not
  confirmed by the owner. To change it, change the two `LOCALID_ROUTE101_BIRCH_ATTACKER_*` sprites on Route 101 (`map.json` or Porymap): the
  battle reads the species from them (`SetUpBattleVarsAndBirchZigzagoon` in `src/battle_controllers.c`).
- The rival takes the duo whose anchor beats the player's: Weedle + Mareep against Aron, Ralts + Starly against Weedle, Aron + Bellsprout
  against Ralts. `VAR_STARTER_MON` 0/1/2 = Aron/Weedle/Ralts (`src/starter_choose.c`), so the vanilla rival scripts and trainer names
  (`_TREECKO`/`_TORCHIC`/`_MUDKIP` = the player's choice 0/1/2) stay. Rival Route 103 is final in structure (duo at the cap). The later
  rival teams only have the duo swapped in, levels and other members are placeholders until their sprint.

| Line | Ability | Mega ability |
|---|---|---|
| Aron | Sturdy | Filter |
| Bellsprout | Storm Drain | Grassy Surge (upstream Innards Out only works when it faints) |
| Weedle | Inner Focus | Adaptability |
| Mareep | Static | Mold Breaker |
| Ralts | Friend Guard | Pixilate |
| Starly | Scrappy, from Staravia on Intimidate | Contrary |

### Cynthia
Five battles. The first three each give one Evo. Booster, the fourth gives the Booster Energy (so it is after badge 5), the fifth is a
test of strength shortly before the Elite Four.
Character: the same Cynthia as in Sinnoh (calm, curious about legends and the bond between people and Pokémon) with the same
goal, but in Hoenn she is a challenger herself, collecting badges on her way to the Champion title, one step ahead of the player.
In Rustboro she has just beaten Roxanne.
Music: every Cynthia battle uses `MUS_VS_CYNTHIA` (chosen by her trainer pic in `GetBattleBGM`), her scripts play
`MUS_ENCOUNTER_CYNTHIA`. `MUS_VS_CYNTHIA_CHAMPION` exists but is not used yet.
1. In front of the Rustboro gym: when the player tries to enter, Cynthia comes out and challenges them. She already has a Gabite,
   because she used an Evo. Booster herself, so the player can evolve something before Roxanne.
   Team in code (`TRAINER_CYNTHIA_1`, Lv15): Roselia, Riolu, Togepi, Gabite as her symbolic ace. Gabite's Bulldoze hits her own
   partners on purpose. Several moves are not learnable at Lv15 (intended, `check-trainers` warns). The event at the gym door is
   in code: stepping in front of the door before badge 1 starts it once (`RustboroCity_EventScript_CynthiaTrigger`,
   `VAR_RUSTBORO_CYNTHIA_STATE`, `FLAG_HIDE_RUSTBORO_CITY_CYNTHIA`); after the win she gives the first Evo. Booster.
2. Fallarbor Town.
3. Not decided yet.
4. Not decided yet (after badge 5).
5. Shortly before the Elite Four.

### Mini bosses
New mini bosses get their own level-cap milestones. Ideas so far: Shelly in Meteor Falls, Steven in Granite Cave 1F (back), Wally in
Petalburg City instead of the catching tutorial. More come from sprint planning. Badge 4 to 5 (cap 36 to 43) has no story battle.

### League
1. **Gym leader gauntlet** before the Elite Four: the player beats every gym leader again in double battles against two leaders at once.
   Each leader brings 3 Pokémon (the engine splits the enemy party between two trainers, so this needs no code).
2. **Elite Four and Champion**: each has 2 teams, one chosen at random per run (32 combinations). The roll is made once and stored, so a
   soft reset cannot change it. A hint in the Pokémon Center before the Elite Four tells the player which combination this run has.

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
| Petalburg Canopy | Gastly (10), alone | Gengarite | Mega Stone; not a pair (`PetalburgCanopy_Static`). The level is a suggestion, not confirmed by the owner. The fog (`WEATHER_FOG_HORIZONTAL`) is decided, including the Misty Terrain it sets in every battle there | In code |
| Rusturf Ravine | Magby (15), Elekid (15) | Magmarizer, Electirizer | Evolution item for the last stage (`RusturfRavine_Static`). The fog (`WEATHER_FOG_HORIZONTAL`) is decided, including the Misty Terrain it sets in every battle there | In code |
| Rusturf Ravine, eastern ledge | Heatran, alone | Open | A later static, decided to stand alone (`RusturfRavine_Static_Late`). So far without a battle: level, item and the way in are open. It shares the location with Magby and Elekid on purpose: the player decides whether to use the Nuzlocke encounter early or to wait for Heatran | Decided idea |

## Redesigned Pokémon
Weak Pokémon that differ from upstream. Add every new one here. Levels are upstream level / level in game after the level scaling.
The changes also apply to trainers and wild Pokémon of the same species. Rule for this first batch: raised stats end at BST 460 at most, so
that the starter duos (405 until Lv55) stay competitive. An ability that left a normal slot is in the hidden slot.

| Line (sprint) | Change | Why |
|---|---|---|
| Sunkern (1) | Sunkern 45/30/45/55/45/30 (HP/Atk/Def/SpA/SpD/Spe), BST 250. Evolves at 18 / 23 instead of by Sun Stone. Sunflora 85/75/70/110/85/30, BST 455, learns Follow Me on evolution | BST 180, and the first Sun Stone is in Mossdeep |
| Burmy (1) | Evolves at 12 / 14. Wormadam (all cloaks) has Overcoat, Mothim Tinted Lens | Nearly defenceless until Lv25 |
| Kricketot (1) | Kricketune 77/100/51/55/51/85, BST 419, Technician | Low damage |
| Wurmple (1) | Beautifly 60/70/50/100/60/85, BST 425, Tailwind at 27 / 34. Dustox 70/50/70/80/90/65, BST 425, Rage Powder at 27 / 34 | Butterfree did everything better |
| Ledyba (1) | Ledian 90 Atk, BST 445, Iron Fist instead of Swarm | 35 Atk |
| Bunnelby (1) | Bunnelby and Diggersby have Huge Power instead of Cheek Pouch (second slot, so 50 %) | Diggersby has 56 Atk |
| Skitty (1) | Both stages have Wonder Skin instead of Normalize. Delcatty 70/65/75/55/75/120, BST 460 | BST 400 |
| Slugma (1) | Evolves at 28 / 35. Magcargo 80/50/120/100/80/30, BST 460 | Evolved at Lv60 |
| Glameow (1) | Evolves at 28 / 35 | Evolved at Lv60 |
| Volbeat, Illumise (1) | Prankster in the first slot | No job after the early game |
| Anorith, Lileep, Sandygast (1) | Evolve at 33 / 47 | Evolved at Lv66 to Lv71 |

## Special evolutions
Evolutions outside the normal methods. Add every new one here.

| From | To | Trigger | Details | Status |
|---|---|---|---|---|
| Every species that has a Paradox form (for example Mismagius) | Its Paradox form (Flutter Mane) | Booster Energy | Exactly 1 Booster Energy in the game, not before badge 5. A species with two Paradox forms becomes one or the other by gender. The item is not used up by the evolution and can be held afterwards (Protosynthesis, Quark Drive). The player can use it as an evolution item only once per run (needs a flag). Species list to be made with `dex.py` | Decided |

## Regional stones
One evolution stone per region turns an original Pokémon into its regional form. Decided by the owner, items and evolutions in code.
- Rule: the stone works where the regional forms do not cover the whole line (there is no Hisuian Cyndaquil), and on every original without an
  evolution of its own. It does nothing where the region has its own first stage of an evolving original (Growlithe).
- It works on the same stage only: Typhlosion becomes Hisuian Typhlosion, Quilava does not react. So a stone never skips a level.
- The player gets exactly one of each, spread over the game. Where: decided in the sprints. No map or script gives one yet. Alola can come
  earlier (Marowak evolves at 35 in game). An early Galar Stone helps Farfetch'd (Route 102), which stays weak until then.
- Tauros always becomes the Combat Breed. That one becomes the Aqua Breed with a Water Stone or the Blaze Breed with a Fire Stone, for good.
- The stone changes the form, not the stage: no Eviolite boost for the fully evolved originals, and the original is not a pre-evolution
  (`IsRegionalStoneEvolution`, `src/pokemon.c`). In Nuzlocke mode the original and the form are one line.
- Upstream's region conditions (`IF_REGION`) stay in the data. They are never met in Hoenn.
- The icons are placeholders (recoloured Water Stone) until the owner draws them.

| Stone | Original that becomes the regional form |
|---|---|
| Alola Stone | Raichu, Exeggutor, Marowak |
| Galar Stone | Weezing, Mr. Mime, Farfetch'd (then Sirfetch'd at 30 in the data, 39 in game), Corsola, Stunfisk, Articuno, Zapdos, Moltres |
| Hisui Stone | Typhlosion, Samurott, Decidueye, Lilligant, Braviary, Sliggoo, Goodra, Avalugg, Qwilfish |
| Paldea Stone | Tauros |

## To do (decided, not in the code yet)
First the structure of the whole game, then one sprint per badge.

**Phase 1: structure**
1. **Game structure**: the type or theme of every gym leader, Elite Four member, rival and new mini boss, and where the mini bosses
   stand. First, because every sprint builds on it.
2. **Weather abilities**: done (see Rules).
   No full ranking up front: the owner builds encounter lists and teams from Pokémon he likes, and redesigns come up in the sprints.
3. **Level scaling**: done (see Rules and the cap table).
4. **Rules in the data**: player move bans, TM list and hidden abilities: done (see Rules). Still open: evolution methods changed
   (show the list of every affected species first); where the player finds the four regional stones (in the sprints); Booster Energy evolutions.
5. **Engine and early game**: wild doubles: done (see Rules). Nuzlocke logic:
   done (see Rules). Early game (Running Shoes, Pokédex and Poké Balls from the rival, optional tutorial): done (see Rules).
   Still open: static encounter logic, the declinable story battles made mandatory (rival on Route 104, Wally in Mauville, rival in Lilycove), Evo. Booster changed to work on any species, 2 gimmick uses per battle (Mega plus Tera on one Pokémon), strong winds
   as a starting status for Winona, random Elite Four teams, and AI Tera timing in doubles (today the first Pokémon with a Tera Type uses it
   as soon as it attacks, see ENGINE_NOTES.md), so that 2 gimmick uses are not spent on the leads. For every skipped event, check that every flag later events need is still
   set (for example Wally). Trees in Littleroot Outcove without collision: the owner does this in Porymap.
6. **HM disks** (see Rules): 8 key items appended after `ITEM_PALDEA_STONE` in `include/constants/items.h` (no existing
   item ID moves, old saves keep loading), registerable to Select, icons from the owner. Code: a fallback to the disk in
   `ScrCmd_checkfieldmove` (`src/scrcmd.c`, covers Cut, Rock Smash, Strength, Waterfall, Dive) and in `PartyHasMonWithSurf`
   (`src/field_player_avatar.c`, Surf from the A button and the party menu); the banner shows the disk species through
   `FLDEFF_FIELD_MOVE_SHOW_MON` (`src/field_effect.c`), which takes a species, instead of a party slot. Fly and Flash get an
   out-of-battle use function in `src/item_use.c`, because they can only be started from the party menu today. Badge checks
   reuse `IsFieldMoveUnlocked` (`src/field_move.c`). Scripts that give the HMs (Rustboro Cutter's House, Granite Cave 1F,
   Mauville House 1, Rusturf Tunnel, Petalburg Wally's House, Route 119, Mossdeep Steven's House, Sootopolis) also give the disk.

**Phase 2: one sprint per badge**, in this order inside each sprint (step 0: the owner adapts the overworld maps in Porymap first). Redesigns of weak Pokémon come up here, from the encounter lists and
teams, judged in the context of these rules (doubles, no EVs, no setup or weather moves, no hidden abilities, new levels) with `dex.py` data.
1. The gym leader's team (6 Pokémon, 31 IVs). It defines the question of the split.
2. What the player can have: starters (sprint 1), wild encounters, statics, gifts, held items found on the maps, the Evo. Boosters from
   Cynthia where they fall in this split. Wild levels follow the new caps.
3. Route trainers, rivals and mini bosses of the split, with IVs by class, and their milestone caps.
4. Re-check the gym leader against fairness rule 1 (two team plans from step 2, `nuzlocke-tester`), because the player's options were
   fixed after the team.
5. From the second sprint on, re-check every earlier split against the new one (shared encounters, items, redesigns, cap changes) and
   adjust earlier splits where needed.

## Open questions
1. **Starter duo, remaining point**: where the six Mega Stones are found.
2. **Cynthia's third and fourth battle**: where?
3. **Gym leader gauntlet**: which leaders are paired?

## Known issues (checked against the repo at commit 2c6ebc240c, expansion 1.16.2)
Remove an entry when it is fixed.

1. **777 of 856 trainers are still single battles** (`dex.py check-trainers --summary`).
2. **`TRAINER_HOWDYGAUDI`** has no levels (so Lv100) and gives Swampert an ability it does not have, which triggers an engine
   assert. `LittlerootTown_EventScript_HowdyGaudi` starts `TRAINER_CYNTHIA_1` instead, and no map object uses that script.
3. **League test setup**: the League warps and Elite Four order were changed for testing (not re-checked). The truck is back to
   upstream (Littleroot, respawn in the player's house).
4. No script gives the player a Tera Orb, Mega Ring or Status Powder (planned: see Gimmick unlocks). Only Cynthia 1 gives an Evo. Booster so far.
5. **Route 116 Terra Cave**: the owner removed the warp at (59, 13) on purpose, but `AbnormalWeather_EventScript_PlaceTilesRoute116North`
   still draws a cave entrance there. While the drought is at that spot, the entrance leads nowhere.

Test baseline: the full `make check` has no failing test. Upstream tests that clash with the rules above are adapted to them, not
listed as failing: protection moves get more PP with `MovesWithPP`, Exp. tests set `FLAG_IS_CHAMPION` (level cap 100) and expect
the bonus Exp. below the cap, battle messages use "Ralts♀", `test/save.c` holds this fork's SaveBlock sizes. The Embargo EV test is
skipped with `ASSUME`, because nobody gains EVs. Any failing test is a new problem.

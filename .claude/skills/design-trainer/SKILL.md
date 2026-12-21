---
name: design-trainer
description: Design or rework a trainer, gym leader, rival, Elite Four or boss team for Evil Emerald's double battles, at Run & Bun difficulty, and write it into trainers.party. Use whenever a team, a fight, a split or a difficulty curve is discussed.
argument-hint: "[trainer or split]"
---
# Design a trainer

## 1. Set the frame
- Read `docs/evil_emerald/DESIGN.md` and `ENGINE_NOTES.md`. Level cap from `src/caps.c`.
- `dex.py trainer <ID>` for the current team, and the teams before and after it: each boss should ask a different question.
- What the player can have: `dex.py roles --wild --level <cap> --maps <maps reachable so far>` plus gifts.
- Decide the importance: route trainer (1 idea, 2-3 Pokémon), mini boss (4-5), boss (6, with items and one gimmick). Every gym leader
  has 6 Pokémon. Every trainer is a mandatory battle that blocks the path, so the player cannot skip a fight to avoid it.

If the owner did not give a theme, offer two or three concepts of one sentence each, with the question each asks the player and your
recommendation. For a single route trainer, just choose.

## 2. Build the team
Use one archetype from the `vgc-knowledge` skill as the plan and adapt it to the level, the ROM's learnsets and what the AI can pilot.

- **Leads are a pair.** They must threaten something on turn 1 that the player can see and answer.
- **The AI is bad at**: defensive switching, saving Tera, coordinating targets, baiting Protect. **It is good at**: damage, KOs, speed
  control it can score, spread moves. So give it redundancy instead of finesse: two sources of speed control, good moves in every slot.
- **Order**: positions 1 and 2 lead. The ace is symbolic only: no `Ace Pokemon` or `Double Ace Pokemon` flag, it may come out early (DESIGN.md, "Trainer aces").
- **Spread moves must not kill the partner.** Earthquake, Surf, Discharge, Explosion: pair with immunity, resistance or Telepathy.
- **Tera Type on one Pokémon only**, because in doubles the AI uses Tera at the first opportunity. Use that: a lead with Tera is an
  opening punch, a Tera ace is a finale. At most one Mega Stone.
- **Moves** should be learnable in this ROM at that level. Exceptions are fine for signature bosses if they are intentional and documented.
  Setup moves, weather moves and Hidden Abilities are banned for the player only: trainers may use them freely.
- **Items** scale with progress: none, berries, type boosters, then Sitrus, Focus Sash, Life Orb, Choice, Assault Vest. No duplicates on bosses.
- **Levels**: every Pokémon at the level cap of that battle (DESIGN.md, "Trainer levels"). Never above the cap.
- `AI: Double Trainer` for normal trainers, `Double Elite Trainer` for bosses.
- No EVs. Natures are fine. IVs by trainer class (DESIGN.md); gym leaders have 31 in every stat, optimized IVs (0 Atk on a special attacker) are allowed.

```
=== TRAINER_EXAMPLE_1 ===
Name: ROXANNE
Class: Leader
Pic: Leader Roxanne
Gender: Female
Music: Female
Double Battle: Yes
AI: Double Elite Trainer

Makuhita @ Oran Berry
Level: 14
Ability: Thick Fat
Adamant Nature
- Fake Out
- Force Palm
- Rock Tomb

Nosepass @ Sitrus Berry
Level: 15
Ability: Magnet Pull
Quiet Nature
- Rock Tomb
- Shock Wave
- Thunder Wave
```

## 3. Prove it
1. `python3 tools/evil/dex.py check-trainers <ID>`: no ERROR, and a reason for every WARN.
2. `dex.py calc` for the hits that define the fight, in both directions. A turn-1 double target may kill one careless lead, but not any
   lead the player could possibly bring.
3. Boss fights: hand the trainer ID, the map list and the intended answer to the `nuzlocke-tester` agent and fix what it finds.
4. If the plan depends on an AI decision (Trick Room turn 1, Follow Me, weather), write an `AI_DOUBLE_BATTLE_TEST` (skill `build-and-test`).

## 4. Hand over
Show the team as a short table, then: the idea in one sentence, the two intended answers with concrete Pokémon the player can own, the most
likely way to lose one, and what only playtesting can tell. Say honestly if the fight is gimmicky, or if it repeats an earlier one.

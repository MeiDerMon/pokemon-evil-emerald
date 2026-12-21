---
name: nuzlocke-balance
description: Judge how good a Pokémon, encounter table, route, starter choice, item or rule is in an Evil Emerald Nuzlocke, and balance encounters, buffs, nerfs and level caps. Use for questions like "is X too strong", "what should Route 104 offer" or "rate this Pokémon".
---
# Nuzlocke value in an all-doubles ROM

Normal tier lists do not transfer: they assume singles, EVs, Protect and official data. Derive the value from this ROM's data.

## What this ROM's rules do to value

| Rule | Goes up | Goes down |
|---|---|---|
| All doubles | Intimidate, Fake Out, redirection, spread moves, speed control, immunities that let the partner use Earthquake or Surf | Passive walls, hazards, slow setup, trapping |
| Moves can miss | Accurate, slightly weaker moves, two ways to remove a threat | Plans that need one 70-85 accuracy hit. In a Nuzlocke, calculate the turn in which it misses |
| Protection moves have 1 PP | Fake Out, Wide Guard, pivoting, bulk, resist berries | Scouting, stalling Trick Room, Tailwind or weather, Protect plus partner KO |
| No EVs | High base stats, natures, abilities that act as stats | Specialists that need a spread to survive or outspeed |
| Permadeath | Reliability: bulk, immunities, recovery, early full evolution | Glass cannons, recoil, sacrifice plays |
| Hard caps | Early evolvers, early key moves | Late bloomers (evolutions late on the cap curve until that split) |
| No self-boosting status moves, no weather moves, no Hidden Abilities for the player | Attacks with a boost effect, partner support, terrain, Tailwind, Trick Room, strong regular abilities | Setup sweepers, weather teams, species whose value is the Hidden Ability |

## Rating a Pokémon
Run `dex.py mon X --level <cap>` and `dex.py roles X --level <cap>`, then judge **per split**, not once for the whole game. Rate only what the
player can have: ignore the hidden ability, self-boosting status moves and weather moves, even if the data still lists them:
1. **Arrival**: map, encounter chance, level, how many splits it is usable. A 5 % slot is not a plan.
2. **Job in doubles**: what does it do on turn 1? What does its partner gain?
3. **Matchups**: the next two or three bosses via `dex.py trainer` and `dex.py calc`. Does it enter safely? How often is it hit by spread moves?
4. **Curve**: evolution levels against the caps, moves gained per split, Evo. Booster use.
5. **Ceiling**: Mega, Tera, late moves.

| Rating | Meaning |
|---|---|
| S | Shapes the run. Other encounters are judged by whether they fit it. More than a few of these per playthrough is a balance problem |
| A | Always in the team once caught, for several splits |
| B | Solves one or two bosses, otherwise replaceable |
| C | Filler or sacrifice, usable with investment |
| D | Boxed. Either buff it, or leave it knowingly as a dead encounter |

Give the splits with the rating ("A until Wattson, then C") and the two facts that decide it. Mark what is judgement.

## Encounter tables
- For every split the likely box needs: one speed control, one Intimidate, Fake Out or redirection, two spread attackers, and an answer to the
  next boss's main type. Check with `dex.py roles --wild --maps ... --level <cap>`, where `0 -- nobody` is a hole.
- A route should be a decision: three to five lines of comparable value with different jobs. One S among Ds means players reset for it.
- Count dupes: with a species clause, lines repeated over many routes make later encounters controllable. Use that deliberately.
- Place power in rare slots carefully, because resetting for it costs the player only time.
- Wild battles are doubles and the player keeps at most one of the pair. Design routes as "which one do you knock out?": check which pairs a table produces.
- A static encounter replaces the route encounter of its location. It should be stronger than the rest of the route, but not an obvious pick
  every run takes: give it a counterweight, such as weak early and strong only later, or a type the player often already has.

## Changing balance
Change one number at a time, show before and after, and name who else is affected (`dex.py move X --learners`, `dex.py find --ability Y`).
Prefer raising weak options to cutting fun ones, unless one option decides every run.

## Benchmarks from other hacks
- **Run & Bun**: no EVs, hard caps per boss, forced Set mode, no bag in trainer battles, healing before gym leaders, and a published AI document so
  that players can predict moves. Its difficulty works because the AI is knowable. If Evil Emerald's AI is meant to be planned around, document it for players.
- **Emerald Kaizo**: less information, more attrition, long gauntlets without healing. The Pocket Center removes attrition here, so the
  difficulty has to come from single fights.
- **Radical Red, Renegade Platinum**: easier references with more tools for the player. Too soft as a target.

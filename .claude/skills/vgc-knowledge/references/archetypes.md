# Doubles archetypes for AI trainers

"AI" rates how well the 1.16.2 trainer AI can pilot the plan (see ENGINE_NOTES.md). "Here" is what this ROM's rules change: protection moves have
1 PP, no EVs. Ratings are judgement. Confirm important ones with an AI test.

| Archetype | Plan and typical pieces | AI | Here | What the player needs |
|---|---|---|---|---|
| **Hyper offence** | Two fast attackers, Focus Sash, priority, double targets | Good | Stronger: almost no Protect. Easily unfair early | Fake Out, Intimidate, resists, own priority |
| **Spread pressure** | Rock Slide, Earthquake, Heat Wave, Blizzard, Muddy Water, Hyper Voice with safe partners | Good | Stronger: hardly any Protect to dodge it, but Rock Slide, Heat Wave and Blizzard can miss | Wide Guard, resists, KO one attacker |
| **Tailwind** | Whimsicott, Tornadus, Talonflame, Pelipper, Murkrow plus slow hitters | Fair: sets it, does not plan the turns | Better, the player cannot Protect it out | Own Tailwind, Trick Room, Taunt, priority |
| **Trick Room** | Setter (Dusclops, Bronzong, Farigiraf, Hatterene), redirection or Fake Out, slow nukes (Torkoal, Conkeldurr, Ursaluna, Rhyperior) | Fair: test that it clicks on turn 1 | Very strong, stalling five turns is hardly possible | Taunt, double the setter, slow Pokémon of their own, Fake Out |
| **Sun** | Drought (Torkoal, Ninetales, Mega Charizard Y), Chlorophyll, Solar Power, Heat Wave, Eruption | Good | Strong | Own weather, Rock, Flash Fire, Dragons |
| **Rain** | Drizzle (Pelipper, Politoed), Swift Swim, Thunder, Hurricane | Good | Makes Thunder and Hurricane reliable, which is worth a lot without EVs | Own weather, Grass, Storm Drain, Water Absorb |
| **Sand** | Sand Stream (Tyranitar, Hippowdon), Sand Rush Excadrill | Good | Rock types gain real bulk without EVs | Fighting, Intimidate, Wide Guard |
| **Snow** | Snow Warning, Slush Rush, Aurora Veil, Blizzard | Good | Makes Blizzard reliable, plus Veil and speed | Steel, Fire, Brick Break, Wide Guard |
| **Redirection and setup** | Follow Me or Rage Powder next to Dragon Dance, Quiver Dance, Calm Mind, Belly Drum | Poor to fair: timing is random | Safer setup, the player has no second Protect either | Spread moves, Taunt, Haze, Roar, double the redirector |
| **Intimidate and pivot balance** | Incineroar, Landorus-T, Parting Shot, U-turn, Fake Out | Poor: needs good switching | Very strong for the **player** | Special attackers, Defiant, Clear Body |
| **Terrain and priority** | Grassy Surge with Grassy Glide, Psychic Surge against priority, Electric Surge with Surge Surfer | Good | Strong | Own terrain, resists, Armor Tail |
| **Perish trap** | Perish Song, Shadow Tag or Mean Look, Fake Out, Protect | Poor | Much weaker without Protect, and frustrating in a Nuzlocke. Avoid | Pivot moves, Ghost types |
| **Ability combos** | Discharge with Lightning Rod, Surf with Water Absorb or Storm Drain, Beat Up with Justified, Earthquake with Levitate or Flying | Fair to good, partly coded | Great for route trainers with one clear idea | Break the pair: remove one half |
| **Status and Encore** | Prankster, Sleep Powder, Will-O-Wisp, Thunder Wave, Encore | Fair | Mostly luck in a Nuzlocke. Use sparingly | Lum Berry, Safeguard, Grass types, Taunt |

## Difficulty curve (Proposed)
1. Before badge 1: one pair, one idea (Intimidate plus spread, weather plus abuser).
2. Badges 2-4: speed control, first full items, first Mega.
3. Badges 5-7: weather and Trick Room with two setters, tech moves against the popular answers, Tera.
4. Elite Four and Champion: teams with two modes, so that a single counter plan is not enough.

## Classic cores to rebuild
Fire/Water/Grass with redirection. Dragon/Steel/Fairy. Gardevoir and Gothitelle control. Landorus-T and Amoonguss. Whimsicott and a Choice Specs dragon. Torkoal and
Lilligant. Politoed and Ludicolo. Tyranitar and Excadrill. Ninetales-Alola and Arctovish. Dusclops and Rhyperior. Togekiss and a Dragon Dancer.
Check availability per split with `dex.py mon`.

---
name: vgc-knowledge
description: Competitive doubles (VGC) knowledge for Evil Emerald - archetypes, cores, every official format since 2009, the current Pokémon Champions metagame - and how to turn it into AI teams. Use when designing teams, picking a theme or homage, or when asked about VGC metas.
---
# VGC knowledge

- [references/archetypes.md](references/archetypes.md): the plans that recur in every format, their pieces and counters, and how well **our AI** can pilot
  them under this ROM's rules. Read this for team design.
- [references/formats.md](references/formats.md): every format with its rules and what defined it, plus World Champion teams. Read this for homages,
  era themes and history questions.
- [references/current-meta.md](references/current-meta.md): a dated snapshot of the current regulation.

## Using it
1. VGC sets are inspiration, never data. Official sets assume Lv50, EVs, Protect with normal PP and other move values. Rebuild each idea with
   `dex.py`: is the Pokémon there, does it learn the move by that level, do the numbers still work?
2. Copy the **relationship** (who enables whom), not the six names. At Lv15 a "Tailwind team" may be one slow, strong pair plus Icy Wind.
3. A human pilot makes many VGC teams work. Check the AI column in archetypes.md first.

## Keeping it current
Regulations change about every three months. If the snapshot is older than its end date, or the question is about "now", search the web first:
official news on pokemon.com for rules and dates, pikalytics.com or limitlessvgc.com for usage and teams. Then update `current-meta.md` with the date and
sources. If the search is impossible, answer from the snapshot and say how old it is. Never present remembered usage numbers as current.

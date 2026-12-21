# Pokémon Evil Emerald

A very hard Nuzlocke ROM hack of Pokémon Emerald in which **every battle is a double battle**. Built on
`rh-hideout/pokeemerald-expansion` (version: `include/constants/expansion.h`). Difficulty target: Run & Bun / Emerald Kaizo.

## Where the truth is
1. **The code in this repo.** This ROM changes moves, stats, abilities, learnsets and rules. Never state a Pokémon fact
   from memory; official-game knowledge is often wrong here.
2. `docs/evil_emerald/DESIGN.md`: decided rules, open questions, known issues. Read it before any design or balance work.
3. `docs/evil_emerald/ENGINE_NOTES.md`: what the battle AI can and cannot do in doubles. Read it before trainer or AI work.
4. Decided is not the same as built: DESIGN.md lists decisions that the code does not have yet under "To do". `dex.py` shows the code.
5. Upstream docs in `docs/tutorials/` (check there before inventing a mechanism) and `docs/STYLEGUIDE.md`.
6. Before changing files covered by `.claude/rules/`, read the matching rule. Path-scoped rules do not load automatically in
   cloud threads or when files are edited by script.

Look facts up with the project's own dex, which reads the sources through the preprocessor:

```
python3 tools/evil/dex.py mon Gardevoir --level 24       # stats, matchups, learnset, locations
python3 tools/evil/dex.py move "Fake Out" --learners
python3 tools/evil/dex.py find --ability Intimidate --wild --level 24
python3 tools/evil/dex.py roles --level 15 --maps Route101 Route102
python3 tools/evil/dex.py calc Kirlia Psychic Combusken --level 24 --nature modest
python3 tools/evil/dex.py trainer ROXANNE_1
python3 tools/evil/dex.py check-trainers --changed       # must print no ERROR before a commit
```

## House rules (details in DESIGN.md)
- Doubles only, wild battles included. Every trainer has `Double Battle: Yes`, at least 2 Pokémon, explicit levels and AI flags.
- Gimmicks: Mega Evolution and Terastallization. No Z-Moves, no Dynamax.
- Nuzlocke is an **optional mode activated once, for good, in Oldale Town** (`FLAG_NUZLOCKE`). Nuzlocke code must be inert when the flag is off.
- A static encounter replaces the normal encounter of its location.
- The player gets no self-boosting status moves (Swords Dance, Calm Mind ...), no weather moves and no Hidden Abilities. Trainers may use all of them.
- Moves keep upstream power and accuracy. The old "100 accuracy, less power" pass is being reverted: do not extend it.
- Every protection move has 1 PP.
- No EVs on either side. Hard level caps (`src/caps.c`), reaching 100 at the Elite Four. Evolution and level-up move levels stay upstream
  in the data and are mapped onto the cap curve by a conversion function in code.
- Anything listed as an open question in DESIGN.md is the owner's call: ask, do not decide silently.

## Code rules
- Stay as close to the original as possible: smallest diff that works, existing patterns, names and helpers first.
  In order of preference: config value, data change, script, C hook in an existing function, new function, new file.
- Never reformat, reorder or "clean up" code you are not changing. It causes merge conflicts with upstream.
- Follow the surrounding file's style. Comments explain why, not what, and only where the code does not.
- Gate behaviour behind existing configs, or a flag from `include/constants/flags.h` renamed from `FLAG_UNUSED_*`.
- Flags, vars, item IDs, species order and SaveBlock layout affect existing saves. Say so when a change breaks them.
- Files ignored by git are generated. Hooks guard this and check trainers, but they do not run in cloud Project threads, so follow
  it yourself. Edit their source (`trainers.party`, `*.json`, `map.json`) instead.

## Build and test
- ROM: `make -j$(nproc) -O all` creates `pokeemerald.gba`. A cold build takes several minutes, incremental ones are fast.
- Engine tests: `make check TESTS="Name prefix"`. The first run builds a separate test ROM and is slow.
- Done means: it builds with no new warnings, `check-trainers --changed` shows no ERROR, changed battle mechanics have a
  test, and you said what you could not verify. Nobody has played it until the owner has: never call a fight "balanced"
  or a script "working in game" on the basis of a build.

## Git
- Work on a branch and keep commits small, one topic each. Push or open a PR only when asked.
- This is a fork, so `gh pr create` targets upstream by default. Always pass `--repo MeiDerMon/pokemon-evil-emerald`.
  Upstream does not accept LLM-written code: never open PRs or issues at `rh-hideout`.

## Working with the owner
- Be a critical sparring partner. Say plainly when an idea is unfair, unfun, exploitable or redundant, give the reason
  and a better option, and let the owner decide. Keep your position unless the argument is good.
- If a missing fact changes the result, ask. Otherwise pick the sensible option and name it.
- Separate what you verified (file and line, dex output, test) from judgement and from guesses.
- Answer in the language the owner writes in. Code, comments and these files are in English.
- When a design question gets decided or a listed issue gets fixed, update DESIGN.md in the same commit.

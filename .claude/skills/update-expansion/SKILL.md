---
name: update-expansion
description: Merge a newer rh-hideout/pokeemerald-expansion release into Evil Emerald.
argument-hint: "[version, e.g. 1.18.0]"
disable-model-invocation: true
---
# Update pokeemerald-expansion to $ARGUMENTS

Only merge tagged releases, never `master` or `upcoming`.

1. Clean working tree, and a fresh branch `update-expansion-<version>` from master.
2. `git remote add RHH https://github.com/rh-hideout/pokeemerald-expansion` if it is missing, then `git fetch RHH --tags`. Cloud checkouts can be
   shallow: the merge needs the common history (`git fetch --unshallow origin` if `git merge-base` finds nothing).
3. Read `docs/changelogs/` of every version in between (from the new tag: `git show <tag>:docs/changelogs/...`). Note refactors that hit our
   own code: items, party menu, summary screen, AI flags, caps, trainers. Note migration scripts (marked with a scroll).
4. `git merge expansion/<version>`. For each conflict: take upstream's structure and re-apply our change on top. Our changes are listed
   with `git diff <old tag>..master -- <file>`.
5. Run the migration scripts that apply, as described in `migration_scripts/README.md`.
6. Check what merges silently: custom item IDs (`ITEM_POCKET_CENTER` and following) against new upstream items, trainer, flag and
   species IDs, new protection moves with more than 1 PP, new species without the Lv12 Protect.
7. `make clean`, full build, `dex.py check-trainers --summary`, and a few tests: `make check TESTS="Protect"`.
8. Re-check every claim in `docs/evil_emerald/ENGINE_NOTES.md` against the new source and update the version in it.
9. Report: conflicts and how you resolved them, behaviour that changes for players, whether old saves still work, and what to
   playtest. Do not merge into master yourself.

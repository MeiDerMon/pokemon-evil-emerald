#!/usr/bin/env bash
# Installs the toolchain in cloud sessions if it is missing, then prints the project state for Claude.
cd "$CLAUDE_PROJECT_DIR" || exit 0
if [ "$CLAUDE_CODE_REMOTE" = true ] && ! command -v arm-none-eabi-gcc >/dev/null; then
    bash tools/evil/setup_cloud.sh >/tmp/evil_setup.log 2>&1 || echo "Toolchain install FAILED, see /tmp/evil_setup.log"
fi
command -v arm-none-eabi-gcc >/dev/null || echo "arm-none-eabi-gcc is missing: run tools/evil/setup_cloud.sh"
v=$(awk '/define EXPANSION_VERSION_(MAJOR|MINOR|PATCH)/{printf "%s%s", s, $3; s="."}' include/constants/expansion.h)
echo "Evil Emerald on expansion $v, branch $(git branch --show-current), $(git status --porcelain | wc -l) uncommitted files."
[ -f pokeemerald.gba ] || echo "No ROM built yet in this checkout: the first build takes several minutes."
python3 tools/evil/dex.py check-trainers --summary 2>/dev/null
exit 0

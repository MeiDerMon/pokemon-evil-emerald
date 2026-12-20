#!/usr/bin/env python3
"""Claude Code hook: keeps edits out of generated files, PRs out of upstream, and checks edited trainers."""
import json, os, re, subprocess, sys

data = json.load(sys.stdin)
root = os.environ.get("CLAUDE_PROJECT_DIR", data.get("cwd", "."))
tool, args = data.get("tool_name"), data.get("tool_input", {})


def block(msg):
    print(msg, file=sys.stderr)
    sys.exit(2)


if tool == "Bash":
    if re.search(r"\bgh\s+pr\s+create\b", args.get("command", "")) and "MeiDerMon/" not in args["command"]:
        block("In this fork `gh pr create` targets rh-hideout by default. Pass --repo MeiDerMon/pokemon-evil-emerald.")
    sys.exit(0)

path = os.path.relpath(os.path.realpath(os.path.join(root, args.get("file_path", ""))), os.path.realpath(root))
if data.get("hook_event_name") == "PreToolUse":
    if path.startswith(("src/", "include/", "data/", "test/")):
        if subprocess.run(["git", "-C", root, "check-ignore", "-q", path]).returncode == 0:
            block(f"{path} is ignored by git, so it is generated. Edit the source it is built from instead.")
elif path == "src/data/trainers.party":
    r = subprocess.run([sys.executable, "tools/evil/dex.py", "check-trainers", "--changed"], cwd=root, capture_output=True, text=True)
    if "ERROR" in r.stdout:
        block("Trainer check failed, fix the ERROR lines:\n" + r.stdout[:6000])
    if "WARN" in r.stdout:
        print(json.dumps({"hookSpecificOutput": {"hookEventName": "PostToolUse",
                                                 "additionalContext": "Trainer check:\n" + r.stdout[:6000]}}))

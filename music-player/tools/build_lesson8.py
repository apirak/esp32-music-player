#!/usr/bin/env python3
"""Build lessons/0008-read-player-code.html from lesson8.template.html + code/player/player.ino.
Re-run after changing player.ino so the lesson shows the same code."""
import os
HERE = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(HERE, "..", "code", "player", "player.ino")).read()
assert "</script" not in src
tpl = open(os.path.join(HERE, "lesson8.template.html")).read()
out = os.path.join(HERE, "..", "lessons", "0008-read-player-code.html")
open(out, "w").write(tpl.replace("%%CODE%%", "\n" + src))
print("Wrote", os.path.normpath(out), "with", src.count("\n"), "code lines")

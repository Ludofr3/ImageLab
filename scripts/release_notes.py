"""Generate Markdown for the release tag checked out by GitHub Actions."""
import re
import subprocess
import sys
from pathlib import Path


def git(*args):
    return subprocess.check_output(["git", *args], encoding="utf-8").rstrip("\n")


tag = sys.argv[1]
stable = re.compile(r"v\d+\.\d+\.\d+")
if not stable.fullmatch(tag):
    sys.exit("Expected tag: vX.Y.Z")

# Follow the release branch; ignore version tags from merged side branches.
previous = None
for commit in git("rev-list", "--first-parent", tag).splitlines()[1:]:
    tags = git("tag", "--points-at", commit, "--sort=-version:refname").splitlines()
    previous = next((name for name in tags if stable.fullmatch(name)), None)
    if previous:
        break

groups = {
    name: [] for name in (
    "Breaking changes", "Features", "Bug fixes", "Performance", "Documentation", "Technical changes", "Other changes"
    )
}

categories = {
    "feat": "Features",
    "fix": "Bug fixes",
    "perf": "Performance",
    "docs": "Documentation",
    **dict.fromkeys(("refactor", "style", "test", "build", "ci", "chore"), "Technical changes")
}

revision = f"{previous}..{tag}" if previous else tag
records = git("log", "--no-merges", "-z", "--format=%s%x00%b", revision).split("\0")

for subject, body in zip(records[::2], records[1::2]):
    match = re.fullmatch(r"([\w-]+)(?:\(([^)]+)\))?(!)?: (.+)", subject)
    kind, scope, bang, title = match.groups() if match else ("", "", "", subject)
    breaking = re.search(r"^BREAKING[ -]CHANGE:\s*(.+(?:\n[ \t]+[^\n]+)*)", body, re.M)
    section = "Breaking changes" if bang or breaking else categories.get(kind.lower(), "Other changes")
    entry = (f"**{scope}** — " if scope else "") + title
    if breaking:
        entry += " — " + " ".join(breaking[1].split())
    groups[section].append(entry)

lines = [f"# ImageLab {tag}", "", f"Since {previous}." if previous else "First release."]
for title, entries in groups.items():
    if entries:
        lines.extend(["", f"## {title}", "", *["- " + e for e in entries]])
Path(sys.argv[2]).write_text("\n".join(lines) + "\n", encoding="utf-8")

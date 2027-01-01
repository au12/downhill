#!/usr/bin/env python3
"""Spelling (US English, everywhere), links and anchors in the docs, and the version. Runs anywhere, needs nothing."""
import re
import subprocess
import sys
from pathlib import Path

root = Path(__file__).resolve().parent.parent
files = subprocess.run(["git", "ls-files", "-co", "--exclude-standard"], cwd=root, capture_output=True, text=True, check=True)
files = [f for f in files.stdout.splitlines() if (root / f).is_file()]
bad = []

british = re.compile("|".join([
    r"(col|fav|flav|neighb|behavi|hon|lab|harb|rum|vap|hum|od|arm)our(?!y)", r"tyre", r"kerb", r"\b(kilo|centi|milli)?metre",
    r"litre", r"centr(e|ing)", r"theatre", r"fibre", r"calibre", r"\bgrey", r"alumini", r"sulph", r"mould", r"plough", r"cheque",
    r"draught", r"licence", r"defence", r"offence", r"pretence", r"programme\b", r"(cata|dia|ana)logue", r"manoeuv", r"whilst",
    r"learnt", r"burnt", r"(to|for|back|after|out|in|up|down)wards\b",
    r"(mode|labe|trave|cance|fue|signa|leve|tunne|channe|dia|tota|equa|riva|peda)ll(ed|ing)", r"(fulfil|instal|enrol|skilful)\b",
    r"(optim|organ|recogn|real|normal|initial|synchron|minim|maxim|summar|custom|equal|special|visual|author|stabil|memor|util"
    r"|general|local|neutral|standard|anal|paral)[iy]s(e|ed|er|ers|ing|ation)\b"]), re.I)
text = re.compile(r"\.(md|py|sh|h|mm|cpp|metal|swift|yml|xml|html|plist)$|^pkg/scripts/")
for f in files:
    if f == "tests/docs_check.py" or not text.search(f):
        continue
    for n, line in enumerate((root / f).read_text().splitlines(), 1):
        for m in british.finditer(re.sub(r"([a-z])([A-Z])", r"\1 \2", line)):
            bad.append(f"{f}:{n}: British spelling: {m[0]}")


def anchors(page):
    body = re.sub(r"```.*?```", "", page.read_text(), flags=re.S)
    return {re.sub(r"[^\w\- ]", "", h.lower()).strip().replace(" ", "-") for h in re.findall(r"^#+ (.+)$", body, re.M)}


for f in files:
    if not f.endswith(".md"):
        continue
    body = re.sub(r"```.*?```", "", (root / f).read_text(), flags=re.S)
    for link in re.findall(r"\]\(([^)\s]+)\)", body) + re.findall(r'(?:href|src|srcset)="([^"]+)"', body):
        if re.match(r"[a-z]+:", link):
            continue
        path, _, anchor = link.partition("#")
        target = (root / f).parent / path if path else root / f
        if not target.exists():
            bad.append(f"{f}: dead link: {link}")
        elif anchor and anchor not in anchors(target):
            bad.append(f"{f}: no such heading: {link}")

version = (root / "VERSION").read_text().strip()
if not re.fullmatch(r"\d+\.\d+\.\d+", version):
    bad.append(f"VERSION: not a version: {version}")
print("\n".join(bad) or f"docs: {len(files)} files, all good")
sys.exit(bool(bad))

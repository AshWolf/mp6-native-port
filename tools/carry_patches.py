#!/usr/bin/env python3
"""Carry compat/decomp/ patches from the pinned decomp to a newer revision.

For each patch: base = old file, ours = old file with the patch, theirs = the
new file (followed through upstream renames). Identifiers that upstream renamed
one-for-one are renamed in base and ours first, then the three are merged.

Writes under build/carry/:
  patches/<new path>.patch  zero-context patches that merged without conflict
  merged/<new path>         files with conflict markers, to resolve by hand
  report.txt                one line per patch

Resolve a file in merged/, then turn it into a patch with --finish <new path>.
Neither compat/decomp/ nor the pin is changed. A clean merge is only textual:
it still has to compile.

  python tools/carry_patches.py OLD_DECOMP NEW_DECOMP
  python tools/carry_patches.py OLD_DECOMP NEW_DECOMP --finish src/game/data.c
"""
import argparse
import collections
import difflib
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from apply_patches import apply_unified_diff, discover_patches  # noqa: E402

PATCHES = os.path.join(ROOT, "compat", "decomp")
OUT = os.path.join(ROOT, "build", "carry")
TOKEN = re.compile(r"[A-Za-z_]\w*|\d[\w.]*|\s+|.", re.S)
NO_WINDOW = 0x08000000 if os.name == "nt" else 0


def read(path):
    with open(path, encoding="utf-8", errors="surrogateescape", newline="") as fh:
        return fh.read().replace("\r\n", "\n")


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", errors="surrogateescape", newline="\n") as fh:
        fh.write(text)


def git(repo, *args):
    return subprocess.run(["git", "-C", repo, *args], capture_output=True, text=True,
                          check=True, creationflags=NO_WINDOW).stdout.strip()


def renamed_files(old, new):
    """{old path: new path}. NEW must contain OLD's commit."""
    out = git(new, "diff", "-M30%", "--name-status", git(old, "rev-parse", "HEAD"), "HEAD",
              "--", "src", "include")
    rows = (line.split("\t") for line in out.splitlines() if line.startswith("R"))
    return {row[1]: row[2] for row in rows}


def renamed_identifiers(base, theirs):
    """Identifiers upstream replaced by exactly one other name in this file."""
    a, b = base.splitlines(), theirs.splitlines()
    seen = collections.defaultdict(set)
    matcher = difflib.SequenceMatcher(None, a, b)
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag != "replace" or i2 - i1 != j2 - j1:
            continue
        for old_line, new_line in zip(a[i1:i2], b[j1:j2]):
            x, y = TOKEN.findall(old_line), TOKEN.findall(new_line)
            if len(x) != len(y):
                continue
            for left, right in zip(x, y):
                if left != right and re.match(r"[A-Za-z_]", left) and re.match(r"[A-Za-z_]", right):
                    seen[left].add(right)
    still_there = set(TOKEN.findall(theirs))
    return {k: next(iter(v)) for k, v in seen.items() if len(v) == 1 and k not in still_there}


def merge(ours, base, theirs):
    with tempfile.TemporaryDirectory() as tmp:
        names = []
        for name, text in (("PORT", ours), ("OLD", base), ("NEW", theirs)):
            write(os.path.join(tmp, name), text)
            names.append(os.path.join(tmp, name))
        proc = subprocess.run(["git", "merge-file", "-p", "--diff3", "-L", "PORT", "-L", "OLD",
                               "-L", "NEW", *names], capture_output=True, creationflags=NO_WINDOW)
    if proc.returncode < 0 or proc.returncode > 127:
        raise RuntimeError(proc.stderr.decode(errors="replace"))
    return proc.returncode, proc.stdout.decode("utf-8", "surrogateescape")


def make_patch(theirs, merged, path):
    lines = difflib.unified_diff(theirs.splitlines(True), merged.splitlines(True),
                                 "a/" + path, "b/" + path, n=0)
    out = []
    for line in lines:
        out.append(line)
        if not line.endswith("\n"):
            out.append("\n\\ No newline at end of file\n")
    return "".join(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("old")
    ap.add_argument("new")
    ap.add_argument("--finish", metavar="PATH")
    args = ap.parse_args()

    if args.finish:
        merged = read(os.path.join(OUT, "merged", args.finish))
        if re.search(r"^(<<<<<<< PORT|>>>>>>> NEW)$", merged, re.M):
            sys.exit("conflict markers remain in " + args.finish)
        theirs = read(os.path.join(args.new, args.finish))
        write(os.path.join(OUT, "patches", args.finish + ".patch"),
              make_patch(theirs, merged, args.finish))
        return

    moves = renamed_files(args.old, args.new)
    counts = collections.Counter()
    report = []
    for rel in discover_patches(PATCHES):
        target = moves.get(rel, rel)
        if not os.path.exists(os.path.join(args.new, target)):
            counts["gone"] += 1
            report.append(f"gone - {rel}")
            continue
        base = read(os.path.join(args.old, rel))
        ours = apply_unified_diff(base, read(os.path.join(PATCHES, rel + ".patch")), rel)
        theirs = read(os.path.join(args.new, target))
        names = renamed_identifiers(base, theirs)

        def rename(text):
            return "".join(names.get(t, t) for t in TOKEN.findall(text))

        conflicts, merged = merge(rename(ours), rename(base), theirs)
        state = "conflict" if conflicts else "clean"
        counts[state] += 1
        counts["regions"] += conflicts
        if conflicts:
            write(os.path.join(OUT, "merged", target), merged)
        else:
            write(os.path.join(OUT, "patches", target + ".patch"), make_patch(theirs, merged, target))
        report.append(f"{state} {conflicts} {target}" + (f" (was {rel})" if target != rel else ""))
    write(os.path.join(OUT, "report.txt"), "\n".join(report) + "\n")
    print(dict(counts))


if __name__ == "__main__":
    main()

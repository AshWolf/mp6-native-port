"""Regenerate a compat/decomp patch from an edited copy of a decomp file (local mod tool).

Workflow: copy build/patched-src/<rel> somewhere, edit it, then

    python tools/make_decomp_patch.py src/board/masu.c path/to/edited/masu.c

writes compat/decomp/<rel, "/" as "__">.patch as a zero-context unified diff of the pinned decomp file ->
the edited file (the format the existing patches use), and verifies that apply_patches turns
the pinned file back into exactly the edited text. Not for src/REL files that carry a
src/rel_state block (those are appended after the patch).
"""
import difflib
import os
import sys

TOOLS = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, TOOLS)
import apply_patches  # noqa: E402

NATIVE_ROOT = os.path.dirname(TOOLS)


def main():
    if len(sys.argv) != 3:
        print(__doc__)
        return 1
    rel, edited_path = sys.argv[1].replace("\\", "/"), sys.argv[2]
    root = apply_patches.DEFAULT_DECOMP
    # Universal newlines on read, exactly as apply_patches.apply_all reads.
    with open(os.path.join(root, *rel.split("/")), encoding="utf-8", errors="surrogateescape") as f:
        original = f.read()
    with open(edited_path, encoding="utf-8", errors="surrogateescape") as f:
        edited = f.read()
    a = original.splitlines(keepends=True)
    b = edited.splitlines(keepends=True)
    lines = list(difflib.unified_diff(a, b, fromfile="a/" + rel, tofile="b/" + rel, n=0))
    out = []
    for line in lines:
        if line.startswith("---") or line.startswith("+++"):
            out.append(line.rstrip("\n") + "\n")
            continue
        if not line.endswith("\n"):
            out.append(line + "\n\\ No newline at end of file\n")
        else:
            out.append(line)
    patch_text = "".join(out)
    if apply_patches.apply_unified_diff(original, patch_text, label=rel) != edited:
        raise SystemExit("round trip failed: the generated patch does not reproduce the edited file")
    patch_path = os.path.join(NATIVE_ROOT, "compat", "decomp", apply_patches.flat_name(rel) + ".patch")
    os.makedirs(os.path.dirname(patch_path), exist_ok=True)
    with open(patch_path, "w", encoding="utf-8", errors="surrogateescape", newline="\n") as f:
        f.write(patch_text)
    print(f"wrote {patch_path} ({sum(1 for l in out if l.startswith('@@'))} hunks)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

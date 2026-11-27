"""Mario Party 4 modules compiled from MP4 source (local mod, starlit-src/mp4).

MP4 code is compiled with the "mp4" flavor in build.compile_one(): COMMON_FLAGS
with the MP4 layer's include dirs first (mp4/include/_shadow -- MP6 headers with
MP4 field-name aliases, same layout -- then mp4/include) and mp4compat.h
force-included right after dolphin_compat.h. Shared Starlit headers are not
touched, so MP6 code compiles exactly as before.

Each module under mp4/rel/<Module>/ is one REL namespace: fn_1_*/lbl_1_* and the
lifecycle names (_prolog/_epilog/_ctors/_dtors/ObjectSetup) get the prefix
"mp4" + <first 4 chars of the module dir>, e.g. m412Dll -> mp4m412_prolog,
matching the row in src/os/dll_bridge.c (MP4_MODULE_DLLS). dll_bridge.c defines
the module's _ctors table, so module.c must not.
"""
import os

import native_namespace

NATIVE_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MP4_ROOT = os.path.join(NATIVE_ROOT, "mp4")
MP4_INCLUDE = os.path.join(MP4_ROOT, "include")
MP4_SHADOW = os.path.join(MP4_INCLUDE, "_shadow")

# Layer sources, compiled once.
LAYER_SOURCES = ("chrman.c", "minigame_seq.c", "objsub.c", "mp4_runtime.c", "mp4_audio_stub.c")

# Module dir -> source units. module.c #includes main.c (so its reset list can
# see main.c's file-scope state), so main.c is not compiled on its own.
MODULES = {
    "m412Dll": ("module.c",),
}

LIFECYCLE = ("_prolog", "_epilog", "_ctors", "_dtors", "ObjectSetup")
REL_FLAGS = ["-D_FDLIBM_H", "-include", "math.h"]  # as native_minigames.py does for RELs


def base_flags(common_flags):
    """COMMON_FLAGS with the MP4 include dirs first and mp4compat.h force-included."""
    out = []
    i = 0
    while i < len(common_flags):
        f = common_flags[i]
        if f == "-include" and i + 1 < len(common_flags) and common_flags[i + 1] == "dolphin_compat.h":
            out += ["-include", "dolphin_compat.h", "-include", "mp4compat.h"]
            i += 2
            continue
        out.append(f)
        i += 1
    # Keep the leading "-target <triple>" pair first.
    return out[:2] + ["-I", MP4_SHADOW, "-I", MP4_INCLUDE] + out[2:]


def _module_headers(module):
    rel_inc = os.path.join(MP4_INCLUDE, "REL")
    out = []
    for name in sorted(os.listdir(rel_inc)):
        if name.lower().startswith(module[:4].lower()):
            path = os.path.join(rel_inc, name)
            if os.path.isdir(path):
                for root, _dirs, files in os.walk(path):
                    out += [os.path.join(root, f) for f in sorted(files) if f.endswith(".h")]
            else:
                out.append(path)
    return out


# MP4 boards rebuilt on MP6's board engine: MP6-side code ("common" flavor, no MP4 layer).
# Board dir under mp4/boards -> its units.
BOARDS = {
    "w01": ("board.c",),
    "custom": ("board.c",),  # custom boards w30-w39 (Blender plugin output from the mod folder)
}
# MP6-side support code for those boards (src/mp4).
BOARD_SUPPORT_SOURCES = ("src/mp4/mp4_board.c", "src/mp4/mod_board.c")


def units():
    """[(abs_src, extra_flags, obj_name, flavor)] for every MP4 translation unit."""
    out = []
    for name in LAYER_SOURCES:
        out.append((os.path.join(MP4_ROOT, "src", name), [], "mp4_" + name[:-2] + ".o", "mp4"))
    executor = os.path.join(MP4_ROOT, "rel", "executor.c")
    for module, sources in MODULES.items():
        mod_dir = os.path.join(MP4_ROOT, "rel", module)
        paths = [os.path.join(mod_dir, s) for s in sources]
        scanned = paths + [os.path.join(mod_dir, "main.c"), executor] + _module_headers(module)
        ns = native_namespace.namespace_flags(scanned, "mp4" + module[:4], extra_names=LIFECYCLE)
        flags = ns + REL_FLAGS
        for path in paths + [executor]:
            base = os.path.basename(path)[:-2]
            out.append((path, flags, f"mp4_{module}_{base}.o", "mp4"))
    for rel in BOARD_SUPPORT_SOURCES:
        path = os.path.join(NATIVE_ROOT, *rel.split("/"))
        out.append((path, [], "mp4_" + os.path.basename(rel)[:-2] + ".o", "common"))
    for board, sources in BOARDS.items():
        for name in sources:
            path = os.path.join(MP4_ROOT, "boards", board, name)
            out.append((path, [], f"mp4board_{board}_{name[:-2]}.o", "common"))
    return out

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
LAYER_SOURCES = ("chrman.c", "minigame_seq.c", "objsub.c", "mp4_runtime.c", "mp4_audio.c")

# Module dir -> source units. module.c #includes main.c (so its reset list can
# see main.c's file-scope state), so main.c is not compiled on its own.
MODULES = {
    "m412Dll": ("module.c",),
    "m413Dll": ("module.c",),
    "m418Dll": ("module.c", "sequence_unit.c"),
    "m401Dll": ("module.c", "main_ex_unit.c"),
    "m402Dll": ("module.c",),
    "m403Dll": ("module.c", "scene_unit.c"),
    "m405Dll": ("module.c",),
    "m407dll": ("module.c", "camera_unit.c", "effect_unit.c", "map_unit.c", "player_unit.c", "score_unit.c", "whomp_unit.c", "whomp_score_unit.c"),
    "m410Dll": ("module.c", "game_unit.c", "player_unit.c", "stage_unit.c"),
    "m411Dll": ("module.c",),
    "m414Dll": ("module.c",),
    "m416Dll": ("module.c", "map_unit.c"),
    "m417Dll": ("module.c", "player_unit.c", "sequence_unit.c", "water_unit.c"),
    "m419Dll": ("module.c",),
    "m420dll": ("module.c", "camera_unit.c", "map_unit.c", "player_unit.c", "rand_unit.c"),
    "m421Dll": ("module.c", "map_unit.c", "player_unit.c"),
    "m422Dll": ("module.c",),
    "m423Dll": ("module.c",),
    "m424Dll": ("module.c", "ball_unit.c", "claw_unit.c", "map_unit.c"),
    "m426Dll": ("module.c",),
    "m429Dll": ("module.c",),
    "m430Dll": ("module.c", "player_unit.c", "water_unit.c"),
    "m434Dll": ("module.c", "fish_unit.c", "map_unit.c", "player_unit.c"),
    "m439Dll": ("module.c",),
    "m441Dll": ("module.c",),
    "m408Dll": ("module.c", "camera_unit.c", "object_unit.c", "stage_unit.c"),
    "m409Dll": ("module.c", "cursor_unit.c", "player_unit.c"),
    "m431Dll": ("module.c", "object_unit.c"),
    "m432Dll": ("module.c",),
    "m436Dll": ("module.c", "sequence_unit.c"),
    "m437Dll": ("module.c", "sequence_unit.c"),
    "m438Dll": ("module.c", "fire_unit.c", "map_unit.c"),
    "m440Dll": ("module.c", "object_unit.c"),
    "m443Dll": ("module.c", "map_unit.c", "player_unit.c"),
    "m455Dll": ("module.c", "stage_unit.c"),
    "m456Dll": ("module.c", "stage_unit.c"),
    "m415Dll": ("module.c", "map_unit.c"),
    "m435Dll": ("module.c", "sequence_unit.c"),
    "m406Dll": ("module.c", "map_unit.c", "player_unit.c"),
    "m433Dll": ("module.c", "map_unit.c", "player_unit.c"),
    "m442Dll": ("module.c", "score_unit.c"),
    "m445Dll": ("module.c",),
    "m446Dll": ("module.c", "camera_unit.c", "card_unit.c", "cursor_unit.c", "deck_unit.c", "player_unit.c", "stage_unit.c", "table_unit.c"),
    "m447dll": ("module.c", "block_unit.c", "camera_unit.c", "player_unit.c", "player_col_unit.c", "stage_unit.c"),
    "m448Dll": ("module.c",),
    "m449Dll": ("module.c",),
    "m450Dll": ("module.c",),
    "m451Dll": ("module.c",),
    "m453Dll": ("module.c", "map_unit.c", "score_unit.c"),
    "m457Dll": ("module.c",),
    "m458Dll": ("module.c",),
    "m459dll": ("module.c",),
    "m460Dll": ("module.c", "map_unit.c", "player_unit.c", "score_unit.c"),
    "m461Dll": ("module.c",),
    "m462Dll": ("module.c",),
    "m463Dll": ("module.c",),
    "m425Dll": ("module.c", "thwomp_unit.c"),
    "m427Dll": ("module.c", "map_unit.c", "player_unit.c"),
    "m428Dll": ("module.c", "map_unit.c", "player_unit.c"),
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
    "custom": ("board.c", "boards.c", "shy_guy.c", "space.c", "space_fx.c", "stages.c", "happenings.c", "turns.c", "village.c", "banner.c", "beam.c", "arms.c", "loose.c", "boo.c", "awaken.c", "ice.c", "host.c", "present.c", "lines.c"),  # custom boards w30-w39 (Blender plugin output from the mod folder)
}
# MP6-side support code for those boards (src/mp4).
BOARD_SUPPORT_SOURCES = ("src/mp4/mp4_board.c", "src/mp4/mp4_music.c",
                         "src/mp4/mp4_board_sfx.c", "src/mp4/mg_weights.c", "src/mp4/mp7_board.c",
                         "src/mp4/mp7_pick.c", "src/mp4/mp7_menu.c", "src/mp4/mg_faces.c",
                         "src/mp4/battle_card.c")
# What only the custom boards need (tools/build.py --no-custom-boards leaves it out, and BOARDS["custom"]).
CUSTOM_BOARD_SOURCES = ("src/mp4/mod_board.c", "src/mp4/god_face.c")

# MusyX for MP4 music (extern/musyx, ChanceTimeGame/musyx, MIT) plus its host
# glue. "musyx" flavor: MusyX's own headers only (no decomp -I/-include), the
# PC target, MusyX 1.5.4 (MP4's version: 1.x song headers, 1.5.4 voice code),
# and the seven host hooks renamed so they can't meet Starlit's own AI*/AR*.
MUSYX_ROOT = os.path.join(NATIVE_ROOT, "extern", "musyx")
MUSYX_HOST_SOURCES = ("src/audio/mp4mx_host.c", "src/audio/mp4msm.c")
MUSYX_HOOKS = ("AIRegisterDMACallback", "AIStartDMA", "AIStopDMA", "ARGetStorageAddress",
               "ARGetBaseAddress", "ARGetSize", "ARQGetChunkSize")


def musyx_sources():
    runtime = os.path.join(MUSYX_ROOT, "src", "musyx", "runtime")
    out = []
    for root, _dirs, files in os.walk(runtime):
        for name in sorted(files):
            # hw_lib_dummy.c is the no-hardware stand-in for hw_lib_dolphin.c.
            if name.endswith(".c") and name != "hw_lib_dummy.c":
                out.append(os.path.join(root, name))
    return sorted(out)


def musyx_flags(common_flags):
    """Base flags for the "musyx" flavor: target, debug info and the
    configuration's optimisation from COMMON_FLAGS, nothing decomp-specific."""
    out = list(common_flags[:2]) + ["-g", "-gcodeview", "-fwrapv", "-std=gnu2x", "-w"]
    for opt in ("-O2", "-fno-strict-aliasing", "-DNDEBUG"):
        if opt in common_flags:
            out.append(opt)
    # MusyX's state belongs to the audio thread (and points into its own malloc
    # heap), so savestates must leave it alone: every static goes into the
    # carved-out .mp6hbss/.mp6hdat sections. Force-including is safe here (unlike
    # decomp TUs): no decomp headers, and no -fcommon tentative definitions.
    out += ["-I", os.path.join(NATIVE_ROOT, "include"), "-include", "mp6_host_section.h"]
    out += ["-I", os.path.join(MUSYX_ROOT, "include"),
            "-DMUSY_TARGET=MUSY_TARGET_PC",
            "-DMUSY_VERSION_MAJOR=1", "-DMUSY_VERSION_MINOR=5", "-DMUSY_VERSION_PATCH=4"]
    out += ["-D" + name + "=mp4mx_" + name for name in MUSYX_HOOKS]
    # Vendored third-party code: the debug build's UBSan trapped in hw_dspctrl.c DoDepopFade (a
    # misaligned store, harmless on x86) as soon as MP4 sound started.
    out += ["-fno-sanitize=undefined"]
    return out


def units(custom_boards=True):
    """[(abs_src, extra_flags, obj_name, flavor)] for every MP4 translation unit."""
    out = []
    for name in LAYER_SOURCES:
        out.append((os.path.join(MP4_ROOT, "src", name), [], "mp4_" + name[:-2] + ".o", "mp4"))
    executor = os.path.join(MP4_ROOT, "rel", "executor.c")
    for module, sources in MODULES.items():
        mod_dir = os.path.join(MP4_ROOT, "rel", module)
        paths = [os.path.join(mod_dir, s) for s in sources]
        # Scan every MP4 source in the module dir (the units #include them, and fn_1_* names
        # cross files in multi-file modules), not just the listed units.
        sources = sorted(os.path.join(mod_dir, f) for f in os.listdir(mod_dir) if f.endswith(".c"))
        scanned = sources + [executor] + _module_headers(module)
        ns = native_namespace.namespace_flags(scanned, "mp4" + module[:4], extra_names=LIFECYCLE)
        flags = ns + REL_FLAGS
        for path in paths + [executor]:
            base = os.path.basename(path)[:-2]
            out.append((path, flags, f"mp4_{module}_{base}.o", "mp4"))
    for rel in BOARD_SUPPORT_SOURCES + (CUSTOM_BOARD_SOURCES if custom_boards else ()):
        path = os.path.join(NATIVE_ROOT, *rel.split("/"))
        out.append((path, [], "mp4_" + os.path.basename(rel)[:-2] + ".o", "common"))
    for board, sources in BOARDS.items():
        if board == "custom" and not custom_boards:
            continue
        for name in sources:
            path = os.path.join(MP4_ROOT, "boards", board, name)
            out.append((path, [], f"mp4board_{board}_{name[:-2]}.o", "common"))
    runtime = os.path.join(MUSYX_ROOT, "src", "musyx", "runtime")
    for path in musyx_sources():
        rel = os.path.relpath(path, runtime).replace(os.sep, "_")
        out.append((path, [], "musyx_" + rel[:-2] + ".o", "musyx"))
    for rel in MUSYX_HOST_SOURCES:
        path = os.path.join(NATIVE_ROOT, *rel.split("/"))
        out.append((path, [], "musyx_host_" + os.path.basename(rel)[:-2] + ".o", "musyx"))
    return out

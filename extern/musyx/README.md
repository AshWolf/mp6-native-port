# MusyX (vendored)

From https://github.com/ChanceTimeGame/musyx at `593d0ea` (2026-08-26), MIT
(see LICENSE): AxioDL's decompiled MusyX plus Chance Time's PC backend.

Used by Starlit for MP4 music (`src/audio/mp4mx_host.c`, `src/mp4/mp4_music.c`).
Built by `tools/build.py` as the "musyx" flavor: MUSY_TARGET_PC, version 1.5.4,
host hooks renamed to `mp4mx_*`.

Local changes:
- `src/musyx/runtime/hw_mixer_pc.c`: apply the per-voice parameter patches
  that salBuildCommandList() queues for the five 1 ms sub-frames (voice on/off,
  envelope, pitch, ramp resets). Upstream ignored them, so every note starting
  mid-frame stayed silent and volume ramps overran.

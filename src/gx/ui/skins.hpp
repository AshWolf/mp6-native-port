/* MP6 native port -- the in-game Characters section (Settings > Extras): model skins per character.
 *
 * The library is made by MP4/porting/mkchar.py (charlib.py): models, each built over the characters
 * it was put on, in <MP4 dir>/mods/characters (MP6_SKIN_DIR overrides). This reads its two flat
 * index files, library.txt and selection.txt, and edits selection.txt and active.txt (the list the
 * DVD layer watches, src/dvd/dvd_overlay.c) so a built model goes over a character at once. A model
 * that is not built over that character yet is built by running `py -3 porting/mkchar.py assign`
 * hidden in the background (MP6_SKIN_PYTHON replaces "py -3"); this module never builds anything.
 *
 * Everything runs on the UI thread. Files are re-checked at most twice a second.
 */
#pragma once

#include <string>

namespace mp6::skins {

struct Slot {
    const char *id;    // charslots.py name, also the mkchar.py argument
    const char *label; // shown in the menu
};

int slot_count();
const Slot &slot(int index);

/* Re-reads the files when they changed, and notices a finished build. Cheap; call as often as you like. */
void poll();
/* Changes whenever anything the menu shows changed (files, a build starting or ending). */
unsigned revision();

int model_count();
const std::string &model_id(int model);
const std::string &model_name(int model);
/* The character (slot number) a costume borrows its moves and voice from unless the player changes it. */
int model_base(int model);
/* The model's preview render (front and side view), for the costume select screen. */
std::string model_preview(int model);

/* MP6's own select screen pictures (porting/menu_art.py), <library>/ui. */
std::string menu_art();

/* Model number over this character, or -1 for the stock one. */
int selected(int slot);
/* An imported ready-made pack works for one character only. */
bool can_use(int model, int slot);
/* A current build of this model over this character exists, so choosing it is instant. */
bool is_built(int model, int slot);

enum class Result { Applied, Building, Busy, Failed };
/* Puts the model over the character: instantly when built, otherwise by starting a build. */
Result choose(int slot, int model);
/* The stock character again. */
void stock(int slot);
/* The select screen says a line as soon as a pick is made, before the model goes on: give the
 * character this model's voice now (model -1: its own). sync_voices goes back to what is applied. */
void preview_voice(int slot, int model);
void sync_voices();

bool building();
/* What the menu row shows: "Stock", the model's name, or "<name> (building…)". */
std::string value_text(int slot);
/* "" or the reason the last build failed. */
const std::string &last_error();
/* "" if the library folder exists, else a sentence about where to make one. */
std::string library_hint();

} // namespace mp6::skins

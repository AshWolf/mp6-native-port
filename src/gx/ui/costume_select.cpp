/* MP6 native port -- the Party Mode costume select screen: see mp6_costume_select.h. */
#include "mp6_costume_select.h"
#include "mp6_events.h"

#include "document.hpp"
#include "skins.hpp"
#include "ui.hpp"

#include <aurora/rmlui.hpp>

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

/* The screen's state is driven by the game thread but holds host objects (the document, strings):
 * keep it out of savestates. Must follow the includes, at top level. */
#include "mp6_host_section.h"

namespace {

/* Dolphin pad bits (dolphin/pad.h); this file does not include game headers. */
constexpr unsigned short kLeft = 0x0001, kRight = 0x0002, kDown = 0x0004, kUp = 0x0008;
constexpr unsigned short kTrigR = 0x0020, kTrigL = 0x0040, kA = 0x0100, kB = 0x0200, kX = 0x0400;

constexpr int kColumns = 6;
constexpr int kToadette = 10;
constexpr int kDoneDelay = 45; /* frames the finished line-up stays up */

struct Entry {
    std::string name, image;
    int model; /* library model, or -1 for the stock character */
    int base;  /* CHARNO_*; a costume's can be changed with L/R */
};

enum class Stage { Pick, Difficulty, Ready };

struct Player {
    bool com = false;
    int pad = 0;
    int cursor = 0;
    bool placed = false; /* a CPU cursor has been moved off a taken character */
    int base = 0; /* the base taken once stage != Pick */
    int difficulty = 1;
    Stage stage = Stage::Pick;
};

std::vector<Entry> g_entries;
Player g_players[4];
bool g_toadetteLocked;
int g_maxDifficulty = 2;
int g_done;        /* frames since everyone was ready */
int g_frame;       /* frames since open, so the press that got here isn't read again */
bool g_dirty;
bool g_open;
std::string g_status;

const char *base_name(int base) { return mp6::skins::slot(base).label; }

std::string escape(const std::string &s)
{
    std::string out;
    for (char c : s) {
        if (c == '&') out += "&amp;";
        else if (c == '<') out += "&lt;";
        else if (c == '>') out += "&gt;";
        else if (c == '"') out += "&quot;";
        else out += c;
    }
    return out;
}

/* The player holding this base, or -1. */
int holder(int base, int except)
{
    for (int i = 0; i < 4; ++i)
        if (i != except && g_players[i].stage != Stage::Pick && g_players[i].base == base) return i;
    return -1;
}

bool base_allowed(int base) { return !(g_toadetteLocked && base == kToadette); }

bool base_free(int base, int player) { return base_allowed(base) && holder(base, player) < 0; }

/* Steps a costume's base to the next free one. */
bool cycle_base(Entry &e, int player, int step)
{
    const int count = mp6::skins::slot_count();
    for (int i = 1; i < count; ++i) {
        const int b = (e.base + step * i + count * i) % count;
        if (base_free(b, player)) {
            e.base = b;
            return true;
        }
    }
    return false;
}

/* Who is choosing CPU costumes: the first CPU not ready, once every human is. */
int active_com()
{
    for (const Player &p : g_players)
        if (!p.com && p.stage != Stage::Ready) return -1;
    for (int i = 0; i < 4; ++i)
        if (g_players[i].com && g_players[i].stage != Stage::Ready) return i;
    return -1;
}

const char *kStyle = R"RCSS(
*, *:before, *:after { box-sizing: border-box; }
body { width: 100%; height: 100%; margin: 0; padding: 14dp 24dp; font-family: "Titan One"; font-size: 15dp;
       color: #17100b; background-color: #24405ef4; display: flex; flex-direction: column; z-index: 2; pointer-events: none; }
h { display: block; color: #fff9e7; font-size: 24dp; text-align: center; margin-bottom: 8dp; }
grid { display: flex; flex-wrap: wrap; justify-content: center; align-content: flex-start; flex: 1; }
tile { display: flex; flex-direction: column; align-items: center; width: 15%; height: 31%; margin: 0.6%; padding: 3dp;
       background-color: #fff9e7; border: 4dp #dfbd60; border-radius: 8dp; }
tile.taken { background-color: #9a9a92; border-color: #6f6f68; }
tile img { flex: 1; width: 80%; }
tile big { display: block; flex: 1; font-size: 40dp; color: #c9a646; margin-top: 8dp; }
tile name { display: block; font-size: 15dp; }
tile base { display: block; font-size: 11dp; color: #7a5a1e; }
tags { display: flex; justify-content: center; height: 16dp; }
tag { display: block; font-size: 11dp; color: #ffffff; padding: 0 5dp; margin: 0 1dp; border-radius: 4dp; }
.p0 { background-color: #2668d9; } .p1 { background-color: #d9342b; }
.p2 { background-color: #1f9d46; } .p3 { background-color: #c88a00; }
.b0 { border-color: #2668d9; } .b1 { border-color: #d9342b; } .b2 { border-color: #1f9d46; } .b3 { border-color: #c88a00; }
bar { display: flex; justify-content: center; margin-top: 6dp; }
seat { display: block; width: 23%; margin: 0 0.6%; padding: 5dp; border-radius: 8dp; color: #ffffff; text-align: center; }
seat line { display: block; font-size: 12dp; }
f { display: block; color: #cfe0f5; font-size: 13dp; text-align: center; margin-top: 6dp; }
)RCSS";

class CostumeView : public mp6::ui::Document {
public:
    CostumeView()
        : Document(Rml::String("<rml><head><style>") + kStyle +
                   "</style></head><body><h>Choose your character</h><grid id=\"grid\"/><bar id=\"bar\"/>"
                   "<f id=\"foot\"/></body></rml>")
    {
    }
    void show() override
    {
        if (mDocument != nullptr)
            mDocument->Show(Rml::ModalFlag::None, Rml::FocusFlag::None, Rml::ScrollFlag::None);
    }
    /* Called from the game's step, not update(): update() only runs where the launcher hooked the UI. */
    void refresh()
    {
        if (!g_dirty || mDocument == nullptr) return;
        g_dirty = false;
        render();
    }

private:
    void render()
    {
        const int com = active_com();
        std::string grid;
        for (size_t i = 0; i < g_entries.size(); ++i) {
            const Entry &e = g_entries[i];
            std::string tags, cls;
            int here = -1;
            for (int p = 0; p < 4; ++p) {
                const Player &pl = g_players[p];
                const bool choosing = pl.stage == Stage::Pick && (!pl.com || p == com);
                if ((choosing || pl.stage != Stage::Pick) && pl.cursor == int(i)) {
                    tags += "<tag class=\"p" + std::to_string(p) + "\">" + (pl.com ? "CPU " : "P") +
                            std::to_string(p + 1) + (pl.stage == Stage::Pick ? "" : " OK") + "</tag>";
                    if (here < 0) here = p;
                }
            }
            if (here >= 0) cls = "b" + std::to_string(here);
            const bool mine = here >= 0 && g_players[here].stage != Stage::Pick;
            if (!mine && (holder(e.base, -1) >= 0 || !base_allowed(e.base))) cls += " taken";
            grid += "<tile class=\"" + cls + "\"><tags>" + tags + "</tags>";
            if (!e.image.empty()) /* the preview shows front and side: keep the front */
                grid += "<img src=\"" + escape(e.image) + "\" rect=\"0 170 420 460\"/>";
            else
                grid += "<big>" + escape(e.name.substr(0, 1)) + "</big>";
            grid += "<name>" + escape(e.name) + "</name><base>" +
                    (e.model >= 0 ? std::string("plays as ") + base_name(e.base)
                                  : std::string(base_allowed(e.base) ? "" : "locked")) +
                    "</base></tile>";
        }
        std::string bar;
        static const char *kDifficulty[] = { "Easy", "Normal", "Hard", "Brutal" };
        for (int p = 0; p < 4; ++p) {
            const Player &pl = g_players[p];
            const Entry &e = g_entries[pl.cursor];
            std::string a, b;
            if (pl.stage == Stage::Pick) {
                const bool choosing = !pl.com || p == com;
                a = choosing ? e.name : std::string("waiting");
                if (choosing) b = base_free(e.base, p) ? "choosing" : std::string(base_name(e.base)) + " is taken";
            } else {
                a = e.name;
                if (pl.stage == Stage::Difficulty) b = std::string("&lt; ") + kDifficulty[pl.difficulty] + " &gt;";
                else b = pl.com ? std::string(kDifficulty[pl.difficulty]) : std::string("ready");
            }
            bar += "<seat class=\"p" + std::to_string(p) + "\"><line>" + (pl.com ? "CPU " : "Player ") +
                   std::to_string(p + 1) + "</line><line>" + a + "</line><line>" + b + "</line></seat>";
        }
        if (auto *g = mDocument->GetElementById("grid")) g->SetInnerRML(grid);
        if (auto *b = mDocument->GetElementById("bar")) b->SetInnerRML(bar);
        if (auto *f = mDocument->GetElementById("foot"))
            f->SetInnerRML(!g_status.empty() ? g_status
                                             : std::string("A choose  |  B back  |  L / R change who "
                                                           "a costume plays as  |  X leave"));
    }
};

CostumeView *g_view;

void close_view()
{
    if (g_view != nullptr) g_view->hide(true);
    g_view = nullptr;
    g_open = false;
    mp6::skins::sync_voices(); /* drop the voices of picks that were not applied */
}

/* Turns the picked costumes on and every other character back to stock. A model not yet built over
 * its base is built first (hidden, seconds): false while that is going on. */
bool apply()
{
    int wanted[16];
    std::fill(std::begin(wanted), std::end(wanted), -1);
    for (const Player &p : g_players) wanted[p.base] = g_entries[p.cursor].model;
    if (mp6::skins::building()) return false;
    for (int slot = 0; slot < mp6::skins::slot_count(); ++slot) {
        const int model = wanted[slot];
        if (model < 0) {
            mp6::skins::stock(slot);
        } else if (mp6::skins::selected(slot) != model) {
            if (!mp6::skins::is_built(model, slot) && !mp6::skins::last_error().empty()) {
                mp6::skins::stock(slot); /* the build failed: play as the stock character */
                continue;
            }
            const auto r = mp6::skins::choose(slot, model);
            if (r == mp6::skins::Result::Building || r == mp6::skins::Result::Busy) return false;
            if (r == mp6::skins::Result::Failed) mp6::skins::stock(slot);
        }
    }
    return true;
}

} // namespace

extern "C" int mp6CostumeSelectAvailable(void)
{
    const char *env = std::getenv("MP6_COSTUME_SELECT");
    if (env != nullptr && std::strcmp(env, "0") == 0) return 0;
    return aurora::rmlui::is_initialized() && mp6::skins::model_count() > 0;
}

extern "C" void mp6CostumeSelectOpen(const Mp6CostumePlayer players[4], int toadetteLocked, int maxDifficulty)
{
    mp6::skins::poll();
    g_entries.clear();
    for (int s = 0; s < mp6::skins::slot_count(); ++s) g_entries.push_back({ mp6::skins::slot(s).label, "", -1, s });
    for (int m = 0; m < mp6::skins::model_count(); ++m)
        g_entries.push_back({ mp6::skins::model_name(m), mp6::skins::model_preview(m), m, mp6::skins::model_base(m) });
    g_toadetteLocked = toadetteLocked != 0;
    g_maxDifficulty = maxDifficulty;
    for (int i = 0; i < 4; ++i) {
        Player &p = g_players[i];
        p = Player {};
        p.com = players[i].isCom != 0;
        p.pad = players[i].padNo & 3;
        p.difficulty = std::clamp(players[i].difficulty, 0, maxDifficulty);
        p.cursor = i;
        /* Start on last time's pick: its costume if one is on, else the character itself. */
        const int c = players[i].character;
        if (c >= 0 && c < mp6::skins::slot_count()) {
            p.cursor = c;
            const int model = mp6::skins::selected(c);
            for (size_t e = 0; e < g_entries.size(); ++e)
                if (model >= 0 && g_entries[e].model == model) {
                    p.cursor = int(e);
                    g_entries[e].base = c;
                }
        }
    }
    g_done = 0;
    g_frame = 0;
    g_status.clear();
    g_dirty = true;
    /* The launcher normally loaded this; test runs skip the launcher. Not
     * ui::initialize(): that draws a warm-up frame, which is only safe at boot. */
    static bool fontLoaded = false;
    if (!fontLoaded) {
        Rml::LoadFontFace(mp6::ui::resource_path("fonts/TitanOne-Regular.ttf").string(), false);
        fontLoaded = true;
    }
    close_view();
    auto view = std::make_unique<CostumeView>();
    g_view = view.get();
    mp6::ui::push_document(std::move(view), true, true);
    g_open = true;
    mp6_event_post("costume.open", int(g_entries.size()), "open");
}

extern "C" int mp6CostumeSelectStep(const unsigned short btnDown[4], const unsigned short dirRep[4],
                                    Mp6CostumePlayer players[4], int *sound, int *voice)
{
    *sound = MP6_COSTUME_SE_NONE;
    *voice = -1;
    if (!g_open) return MP6_COSTUME_QUIT;
    mp6::skins::poll();
    if (g_view != nullptr) g_view->refresh();
    if (++g_frame < 15) return MP6_COSTUME_RUNNING;
    const int count = int(g_entries.size());

    auto leave = [&](int result) {
        *sound = MP6_COSTUME_SE_BACK;
        close_view();
        return result;
    };
    for (const Player &p : g_players)
        if (!p.com && (btnDown[p.pad] & kX) && g_done == 0) return leave(MP6_COSTUME_QUIT);

    const int com = active_com();
    for (int i = 0; i < 4; ++i) {
        Player &p = g_players[i];
        if (p.com && i != com) continue;
        const int pad = p.com ? 0 : p.pad;
        const unsigned short btn = btnDown[pad];
        const unsigned short dir = dirRep[pad] | (btn & (kLeft | kRight | kDown | kUp)); /* stick or d-pad */
        if (p.stage == Stage::Pick) {
            /* a CPU whose turn starts on a taken character jumps to the first free one */
            if (p.com && !p.placed) {
                p.placed = true;
                for (int e = 0; !base_free(g_entries[p.cursor].base, i) && e < count; ++e)
                    if (base_free(g_entries[e].base, i)) p.cursor = e;
                g_dirty = true;
            }
            int c = p.cursor;
            if (dir & kLeft) c = (c + count - 1) % count;
            if (dir & kRight) c = (c + 1) % count;
            if (dir & kUp) c = c >= kColumns ? c - kColumns : c;
            if (dir & kDown) c = std::min(c + kColumns, count - 1);
            if (c != p.cursor) {
                p.cursor = c;
                *sound = MP6_COSTUME_SE_MOVE;
                g_dirty = true;
            }
            Entry &e = g_entries[p.cursor];
            if (btn & (kTrigL | kTrigR)) {
                const bool ok = e.model >= 0 && cycle_base(e, i, (btn & kTrigR) ? 1 : -1);
                *sound = ok ? MP6_COSTUME_SE_MOVE : MP6_COSTUME_SE_NO;
                g_dirty = true;
            }
            if (btn & kA) {
                /* a costume whose character is taken moves to the next free one, shown before a second A */
                if (base_free(e.base, i)) {
                    p.base = e.base;
                    p.stage = p.com ? Stage::Difficulty : Stage::Ready;
                    *sound = MP6_COSTUME_SE_PICK;
                    *voice = p.base;
                    mp6::skins::preview_voice(p.base, e.model);
                } else {
                    if (e.model >= 0) cycle_base(e, i, 1);
                    *sound = MP6_COSTUME_SE_NO;
                }
                g_dirty = true;
            } else if (btn & kB) {
                if (p.com) { /* back to the previous CPU, or to the last human */
                    int prev = -1;
                    for (int j = i - 1; j >= 0 && prev < 0; --j)
                        if (g_players[j].com) prev = j;
                    if (prev >= 0) g_players[prev].stage = Stage::Difficulty;
                    else {
                        for (int j = 3; j >= 0; --j)
                            if (!g_players[j].com) {
                                g_players[j].stage = Stage::Pick;
                                prev = j;
                                break;
                            }
                        if (prev < 0) return leave(MP6_COSTUME_BACK);
                    }
                    *sound = MP6_COSTUME_SE_BACK;
                    g_dirty = true;
                } else if (i == 0) {
                    return leave(MP6_COSTUME_BACK);
                }
            }
        } else if (p.stage == Stage::Difficulty) {
            if (dir & (kLeft | kRight)) {
                const int n = g_maxDifficulty + 1;
                p.difficulty = (p.difficulty + ((dir & kRight) ? 1 : n - 1)) % n;
                *sound = MP6_COSTUME_SE_MOVE;
                g_dirty = true;
            }
            if (btn & kA) {
                p.stage = Stage::Ready;
                *sound = MP6_COSTUME_SE_PICK;
                g_dirty = true;
            } else if (btn & kB) {
                p.stage = Stage::Pick;
                *sound = MP6_COSTUME_SE_BACK;
                g_dirty = true;
            }
        } else if ((btn & kB) && !p.com) {
            p.stage = Stage::Pick;
            g_done = 0;
            *sound = MP6_COSTUME_SE_BACK;
            g_dirty = true;
        }
        if (p.com) break; /* one press moves one CPU */
    }

    for (const Player &p : g_players)
        if (p.stage != Stage::Ready) {
            g_done = 0;
            return MP6_COSTUME_RUNNING;
        }
    if (++g_done < kDoneDelay) return MP6_COSTUME_RUNNING;
    if (!apply()) {
        if (g_status.empty()) {
            g_status = "Getting the costumes ready...";
            g_dirty = true;
        }
        return MP6_COSTUME_RUNNING;
    }
    for (int i = 0; i < 4; ++i) {
        players[i].character = g_players[i].base;
        if (g_players[i].com) players[i].difficulty = g_players[i].difficulty;
    }
    close_view();
    mp6_event_post("costume.done", players[0].character, "done");
    return MP6_COSTUME_DONE;
}

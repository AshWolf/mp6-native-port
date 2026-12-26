/* MP6 native port -- the Party Mode costume select screen: see mp6_costume_select.h. */
#include "mp6_costume_select.h"
#include "mp6_events.h"

#include "document.hpp"
#include "skins.hpp"
#include "ui.hpp"

#include <aurora/rmlui.hpp>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <system_error>
#include <memory>
#include <string>
#include <vector>

/* The screen's state is driven by the game thread but holds host objects (the document, strings):
 * keep it out of savestates. Must follow the includes, at top level. */
#include "mp6_host_section.h"

namespace {

/* Dolphin pad bits (dolphin/pad.h); this file does not include game headers. */
constexpr unsigned short kLeft = 0x0001, kRight = 0x0002, kDown = 0x0004, kUp = 0x0008;
constexpr unsigned short kTrigZ = 0x0010, kTrigR = 0x0020, kTrigL = 0x0040, kA = 0x0100, kB = 0x0200, kX = 0x0400;

constexpr int kColumns = 6;
constexpr int kRows = 3; /* a page of the roster: more entries than this go on further pages */
constexpr int kPerPage = kColumns * kRows;
constexpr int kToadette = 10;
constexpr int kDoneDelay = 45; /* frames the finished line-up stays up */

struct Entry {
    std::string name, folder; /* folder: a model's, holding its portraits */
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
int g_page; /* the page shown: that of the cursor moved last */
int g_maxDifficulty = 2;
int g_done;        /* frames since everyone was ready */
int g_frame;       /* frames since open, so the press that got here isn't read again */
bool g_dirty;
bool g_open;
std::string g_status;
std::string g_ui; /* the extracted retail art */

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

int page_count() { return (int(g_entries.size()) + kPerPage - 1) / kPerPage; }

/* The cursor after one direction: left / right off the grid's side turns the page. */
int move_cursor(int c, unsigned short dir)
{
    const int count = int(g_entries.size()), pages = page_count();
    const int page = c / kPerPage, row = c % kPerPage / kColumns, col = c % kColumns;
    if (dir & kLeft)
        c = col > 0 ? c - 1 : std::min((page + pages - 1) % pages * kPerPage + row * kColumns + kColumns - 1, count - 1);
    if (dir & kRight) {
        if (col < kColumns - 1 && c + 1 < count) c = c + 1;
        else c = std::min((page + 1) % pages * kPerPage + row * kColumns, count - 1);
    }
    if ((dir & kUp) && c % kPerPage >= kColumns) c -= kColumns;
    if ((dir & kDown) && c % kPerPage < kPerPage - kColumns && c / kColumns < (count - 1) / kColumns)
        c = std::min(c + kColumns, count - 1);
    return c;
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

/* Laid out in the game's 640x480 pixels over its own scene: everything sits above y = 330, where
 * the retail help line and message window stay (mdparty draws those). The art is the retail
 * screen's, extracted by porting/menu_art.py. */
const char *kStyle = R"RCSS(
body { position: absolute; width: 100%; height: 100%; margin: 0; padding: 0; font-family: "Titan One";
       color: #ffffff; z-index: 2; pointer-events: none; }
stage { position: absolute; left: 50%; top: 0; width: 133.333vh; height: 100vh; margin-left: -66.667vh; }
img, t { position: absolute; display: block; }
img.taken { image-color: #6c6c74; }
t { text-align: center; white-space: nowrap; font-effect: outline(2dp #1b2a6b); }
)RCSS";

/* game pixels -> vh */
std::string px(float v)
{
    char out[24];
    std::snprintf(out, sizeof(out), "%.3fvh", v / 4.8f);
    return out;
}

std::string place(float x, float y, float w, float h)
{
    return "left:" + px(x) + ";top:" + px(y) + ";width:" + px(w) + ";height:" + px(h) + ";";
}

std::string image(const std::string &file, float x, float y, float w, float h, const char *cls = "")
{
    return "<img class=\"" + std::string(cls) + "\" src=\"" + escape(file) + "\" style=\"" + place(x, y, w, h) + "\"/>";
}

std::string text(const std::string &words, float cx, float y, float size)
{
    return "<t style=\"" + place(cx - 120, y, 240, size + 4) + "font-size:" + px(size) + ";\">" + words + "</t>";
}

class CostumeView : public mp6::ui::Document {
public:
    CostumeView()
        : Document(Rml::String("<rml><head><style>") + kStyle + "</style></head><body><stage id=\"stage\"/></body></rml>")
    {
    }
    void show() override
    {
        if (mDocument != nullptr)
            mDocument->Show(Rml::ModalFlag::None, Rml::FocusFlag::None, Rml::ScrollFlag::None);
    }
    void conceal()
    {
        if (mDocument != nullptr) mDocument->Hide();
    }
    /* Called from the game's step, not update(): update() only runs where the launcher hooked the UI. */
    void refresh()
    {
        if (!g_dirty || mDocument == nullptr) return;
        g_dirty = false;
        render();
    }

private:
    /* The portrait of an entry; the picked frame winks, as the retail cards do. */
    static std::string face(const Entry &e, bool picked)
    {
        const char *frame = picked ? "1.png" : "0.png";
        if (e.model >= 0) return e.folder + "/portrait_" + frame;
        return g_ui + "/face" + std::to_string(e.base) + "_" + frame;
    }

    void render()
    {
        static const char *kSeat[] = { "p1", "p2", "p3", "p4" };
        static const char *kDifficulty[] = { "weak", "normal", "hard", "brutal" };
        const int com = active_com();
        std::string out;

        /* the four players along the top */
        for (int p = 0; p < 4; ++p) {
            const Player &pl = g_players[p];
            const Entry &e = g_entries[pl.cursor];
            const float cx = 176.0f + 96.0f * p;
            const bool choosing = pl.stage == Stage::Pick && (!pl.com || p == com);
            const bool picked = pl.stage != Stage::Pick;
            out += image(picked || choosing ? face(e, picked) : g_ui + (pl.com ? "/cpu_face.png" : "/man_face.png"),
                         cx - 30, 6, 60, 60);
            out += image(g_ui + "/tag_" + (pl.com ? "cpu" : kSeat[p]) + ".png", cx - 22, 57, 44, 22);
            if (choosing || picked) {
                out += text(escape(e.name), cx, 78, 12);
                if (pl.com && picked) {
                    out += image(g_ui + "/tag_" + kDifficulty[pl.difficulty] + ".png", cx - 22, 92, 44, 22);
                    if (pl.stage == Stage::Difficulty) out += text("&lt;", cx - 34, 95, 14) + text("&gt;", cx + 34, 95, 14);
                } else if (e.model >= 0) {
                    out += text(std::string("as ") + base_name(e.base), cx, 93, 10);
                }
            }
        }

        /* the roster */
        const int pages = page_count();
        const int page = std::clamp(g_page, 0, pages - 1);
        const float pitch = 70.0f, size = pitch - 4;
        for (size_t i = size_t(page) * kPerPage; i < g_entries.size() && i < size_t(page + 1) * kPerPage; ++i) {
            const Entry &e = g_entries[i];
            const float cx = 320.0f + 74.0f * (float(i % kColumns) - (kColumns - 1) / 2.0f);
            const float y = 112.0f + pitch * float(i % kPerPage / kColumns);
            bool mine = false;
            std::string marks;
            int here = 0;
            for (int p = 0; p < 4; ++p) {
                const Player &pl = g_players[p];
                const bool choosing = pl.stage == Stage::Pick && (!pl.com || p == com);
                if ((!choosing && pl.stage == Stage::Pick) || pl.cursor != int(i)) continue;
                mine = mine || pl.stage != Stage::Pick;
                const char *seat = pl.com ? "cpu" : kSeat[p];
                const float grow = choosing ? 6.0f : 2.0f;
                marks += image(g_ui + "/ring_" + seat + ".png", cx - size / 2 - grow, y - grow, size + 2 * grow,
                               size + 2 * grow);
                marks += image(g_ui + "/tag_" + seat + ".png", cx - size / 2 - 8 + 26.0f * here, y - 8, 34, 17);
                ++here;
            }
            const bool taken = !mine && (holder(e.base, -1) >= 0 || !base_allowed(e.base));
            out += image(face(e, mine), cx - size / 2, y, size, size, taken ? "taken" : "");
            out += marks;
        }
        bool costume = false; /* someone choosing is on a model: say what L / R do */
        for (int p = 0; p < 4; ++p) {
            const Player &pl = g_players[p];
            if (pl.stage == Stage::Pick && (!pl.com || p == com) && g_entries[pl.cursor].model >= 0) costume = true;
        }
        std::string hint = g_status;
        if (hint.empty()) {
            if (pages > 1) hint = "Page " + std::to_string(page + 1) + " / " + std::to_string(pages) + "  (Z: next)";
            if (costume) hint += std::string(hint.empty() ? "" : " | ") + "L / R: change who it plays as";
        }
        if (!hint.empty()) out += text(hint, 320, 324, 11);
        if (auto *s = mDocument->GetElementById("stage")) s->SetInnerRML(out);
    }
};

/* Made once and never freed, only shown and hidden: it is not on the UI's document stacks, which
 * are not updated or torn down on every way into and out of the game. */
CostumeView *g_view;

void close_view()
{
    if (g_view != nullptr) g_view->conceal();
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
    if (!aurora::rmlui::is_initialized() || mp6::skins::model_count() == 0) return 0;
    /* without the art porting/menu_art.py extracts, the retail cards stay */
    const std::filesystem::path preview(mp6::skins::model_preview(0));
    std::error_code error;
    return std::filesystem::exists(preview.parent_path().parent_path().parent_path() / "ui" / "face0_0.png", error);
}

extern "C" void mp6CostumeSelectOpen(const Mp6CostumePlayer players[4], int toadetteLocked, int maxDifficulty)
{
    mp6::skins::poll();
    g_entries.clear();
    for (int s = 0; s < mp6::skins::slot_count(); ++s) g_entries.push_back({ mp6::skins::slot(s).label, "", -1, s });
    for (int m = 0; m < mp6::skins::model_count(); ++m)
        {
        const std::filesystem::path preview(mp6::skins::model_preview(m));
        /* <library>/models/<id>/preview.png: the retail art is <library>/ui */
        if (!preview.empty()) g_ui = (preview.parent_path().parent_path().parent_path() / "ui").generic_string();
        g_entries.push_back({ mp6::skins::model_name(m), preview.parent_path().generic_string(), m, mp6::skins::model_base(m) });
    }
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
    g_page = 0;
    for (const Player &p : g_players)
        if (!p.com) {
            g_page = p.cursor / kPerPage;
            break;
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
    if (g_view == nullptr) g_view = new CostumeView;
    g_view->show();
    g_open = true;
    mp6_event_post("costume.open", int(g_entries.size()), "open");
}

extern "C" int mp6CostumeSelectPrompt(int *cpusLeft)
{
    const int com = active_com();
    int left = 0;
    for (const Player &p : g_players)
        if (p.com && p.stage != Stage::Ready) ++left;
    *cpusLeft = left;
    bool ready = true;
    for (const Player &p : g_players) ready = ready && p.stage == Stage::Ready;
    if (ready) return MP6_COSTUME_PROMPT_NONE;
    if (com < 0) return MP6_COSTUME_PROMPT_HUMAN;
    return g_players[com].stage == Stage::Difficulty ? MP6_COSTUME_PROMPT_DIFFICULTY : MP6_COSTUME_PROMPT_CPU;
}

extern "C" int mp6CostumeSelectStep(const unsigned short btnDown[4], const unsigned char dirRep[4],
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
                g_page = -1; /* its page, set below */
                for (int e = 0; !base_free(g_entries[p.cursor].base, i) && e < count; ++e)
                    if (base_free(g_entries[e].base, i)) p.cursor = e;
                g_dirty = true;
            }
            if (g_page < 0) g_page = p.cursor / kPerPage;
            int c = move_cursor(p.cursor, dir);
            if ((btn & kTrigZ) && page_count() > 1)
                c = std::min((c / kPerPage + 1) % page_count() * kPerPage + c % kPerPage, count - 1);
            if (dir || btn) g_page = c / kPerPage; /* show the page of whoever is acting */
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
    {   /* test scripts: each player's cursor and stage as they change */
        static int seen[4] = { -1, -1, -1, -1 };
        for (int i = 0; i < 4; ++i) {
            const int now = g_players[i].cursor * 10 + int(g_players[i].stage);
            if (now == seen[i]) continue;
            seen[i] = now;
            char value[24];
            std::snprintf(value, sizeof(value), "p%d%s_%d_%d", i + 1, g_players[i].com ? "com" : "", g_players[i].cursor,
                          int(g_players[i].stage));
            mp6_event_post("costume.cursor", g_page, value);
        }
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

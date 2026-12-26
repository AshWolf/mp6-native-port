/* MP6 native port -- the in-game Characters section: see skins.hpp. */
#include "skins.hpp"

#include <chrono>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

/* Every file-scope static here is host state (a process handle, file stamps), not game simulation:
 * keep it out of savestates. Must follow the includes, at top level. */
#include "mp6_host_section.h"

namespace fs = std::filesystem;

extern "C" void mp6_costume_voice_set(int charNo, const char *dir); /* src/audio/costume_voice.c */
extern "C" void mp6_costume_name_set(int charNo, const char *name);
extern "C" void mp6_costume_card_set(int charNo, const char *path);
extern "C" void mp6_costume_icons_set(int charNo, const char *path);
extern "C" void (*mp6_costume_sync_hook)(void);

namespace mp6::skins {
void sync_voices();
namespace {

const Slot kSlots[] = {
    { "mario", "Mario" }, { "luigi", "Luigi" }, { "peach", "Peach" }, { "yoshi", "Yoshi" },
    { "wario", "Wario" }, { "daisy", "Daisy" }, { "waluigi", "Waluigi" }, { "toad", "Toad" },
    { "boo", "Boo" }, { "koopakid", "Koopa Kid" }, { "toadette", "Toadette" },
};
constexpr int kSlotCount = int(sizeof(kSlots) / sizeof(kSlots[0]));

struct Model {
    std::string id, name, onlySlot; // onlySlot: "" or the one character an imported pack fits
    std::string base;               // default base character for the costume select
};
struct Build {
    std::string model, slot, folder;
    bool current = false;
};

std::vector<Model> g_models;
std::vector<Build> g_builds;
std::map<std::string, std::string> g_selection; // slot id -> build folder name
fs::path g_root;
bool g_rootResolved = false;
fs::file_time_type g_libStamp, g_selStamp;
bool g_haveStamps = false;
std::chrono::steady_clock::time_point g_nextPoll;
std::string g_error;
unsigned g_rev = 1;
int g_buildSlot = -1;
std::string g_buildModel;
#ifdef _WIN32
HANDLE g_proc = nullptr;
#endif

fs::path mp4_dir()
{
    fs::path p(__FILE__); // .../MP4/starlit-src/src/gx/ui/skins.cpp
    for (int i = 0; i < 5 && !p.empty(); ++i) p = p.parent_path();
    return p;
}

const fs::path &root()
{
    if (!g_rootResolved) {
        g_rootResolved = true;
        if (const char *env = std::getenv("MP6_SKIN_DIR"); env != nullptr && env[0] != '\0') {
            g_root = env;
        } else {
            g_root = mp4_dir() / "mods" / "characters";
            std::error_code ec;
            if (!fs::is_directory(g_root, ec)) {
                for (const char *rel : { "../mods/characters", "mods/characters" }) {
                    if (fs::is_directory(rel, ec)) {
                        g_root = fs::absolute(rel, ec);
                        break;
                    }
                }
            }
        }
    }
    return g_root;
}

std::vector<std::vector<std::string>> read_rows(const fs::path &file)
{
    std::vector<std::vector<std::string>> rows;
    std::ifstream in(file, std::ios::binary);
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        std::vector<std::string> cols;
        std::stringstream ss(line);
        std::string c;
        while (std::getline(ss, c, '\t')) cols.push_back(c);
        if (line.back() == '\t') cols.emplace_back();
        rows.push_back(std::move(cols));
    }
    return rows;
}

fs::file_time_type stamp(const fs::path &p)
{
    std::error_code ec;
    auto t = fs::last_write_time(p, ec);
    return ec ? fs::file_time_type::min() : t;
}

std::string voice_dir(int model)
{
    std::error_code ec;
    if (model < 0 || model >= int(g_models.size())) return "";
    fs::path dir = root() / "models" / g_models[model].id / "voice";
    return fs::is_directory(dir, ec) ? dir.string() : std::string();
}

void reload()
{
    g_models.clear();
    g_builds.clear();
    g_selection.clear();
    for (auto &r : read_rows(root() / "library.txt")) {
        if (r[0] == "M" && r.size() >= 3) {
            g_models.push_back({ r[1], r[2], r.size() > 3 && r[3] != "-" ? r[3] : "",
                                r.size() > 4 ? r[4] : "" });
        } else if (r[0] == "B" && r.size() >= 5) {
            g_builds.push_back({ r[1], r[2], r[3], r[4] == "1" });
        }
    }
    for (auto &r : read_rows(root() / "selection.txt")) {
        if (r.size() >= 2) g_selection[r[0]] = r[1];
    }
    g_libStamp = stamp(root() / "library.txt");
    g_selStamp = stamp(root() / "selection.txt");
    g_haveStamps = true;
    ++g_rev;
    sync_voices();
}

int slot_index(const std::string &id)
{
    for (int i = 0; i < kSlotCount; ++i)
        if (id == kSlots[i].id) return i;
    return -1;
}

int model_index(const std::string &id)
{
    for (size_t i = 0; i < g_models.size(); ++i)
        if (g_models[i].id == id) return int(i);
    return -1;
}

const Build *find_build(int model, int slot)
{
    if (model < 0 || model >= int(g_models.size())) return nullptr;
    for (auto &b : g_builds)
        if (b.model == g_models[model].id && b.slot == kSlots[slot].id && b.current) return &b;
    return nullptr;
}

bool replace_file(const fs::path &tmp, const fs::path &dst)
{
#ifdef _WIN32
    return MoveFileExW(tmp.c_str(), dst.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
    std::error_code ec;
    fs::rename(tmp, dst, ec);
    return !ec;
#endif
}

bool write_text(const fs::path &dst, const std::string &text)
{
    fs::path tmp = dst;
    tmp += ".tmp";
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out) return false;
        out << text;
        if (!out) return false;
    }
    return replace_file(tmp, dst);
}

/* selection.txt and active.txt (the list the DVD layer watches), from g_selection. */
bool save_selection()
{
    sync_voices();
    std::string sel;
    std::string active = "# Skins Starlit is using right now, one folder per line. Written by the in-game menu;\n"
                         "# Starlit re-reads this while the game runs.\n";
    for (auto &[slot, folder] : g_selection) {
        sel += slot + "\t" + folder + "\n";
        std::error_code ec;
        active += fs::absolute(root() / folder, ec).string() + "\n";
    }
    if (!write_text(root() / "selection.txt", sel) || !write_text(root() / "active.txt", active)) {
        g_error = "Couldn't write the character selection files.";
        return false;
    }
    g_selStamp = stamp(root() / "selection.txt");
    return true;
}

bool safe_word(const std::string &s)
{
    if (s.empty()) return false;
    for (char c : s)
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_')) return false;
    return true;
}

bool start_build(int slot, int model)
{
#ifdef _WIN32
    const std::string &id = g_models[model].id;
    if (!safe_word(id)) {
        g_error = "That model's name isn't usable from the menu; use the picker window.";
        return false;
    }
    fs::path script = mp4_dir() / "porting" / "mkchar.py";
    std::error_code ec;
    if (!fs::exists(script, ec)) {
        g_error = "mkchar.py was not found next to the game.";
        return false;
    }
    const char *py = std::getenv("MP6_SKIN_PYTHON");
    std::string cmd = std::string(py != nullptr && py[0] != '\0' ? py : "py -3") + " \"" + script.string() +
                      "\" assign " + id + " " + kSlots[slot].id;
    STARTUPINFOA si {};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi {};
    std::string workDir = mp4_dir().string();
    if (!CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, workDir.c_str(), &si, &pi)) {
        g_error = "Couldn't start Python to build it (set MP6_SKIN_PYTHON, or use the picker window).";
        return false;
    }
    CloseHandle(pi.hThread);
    g_proc = pi.hProcess;
    g_buildSlot = slot;
    g_buildModel = g_models[model].name;
    g_error.clear();
    ++g_rev;
    return true;
#else
    (void)slot;
    (void)model;
    g_error = "Building models is only available on Windows; use the picker window.";
    return false;
#endif
}

} // namespace

void preview_voice(int slot, int model)
{
    if (slot >= 0 && slot < kSlotCount) mp6_costume_voice_set(slot, voice_dir(model).c_str());
}

/* Each character takes the voice, name, card and icons of the model over it, if that model has them. */
void sync_voices()
{
    for (int slot = 0; slot < kSlotCount; ++slot) {
        int model = -1;
        auto it = g_selection.find(kSlots[slot].id);
        if (it != g_selection.end())
            for (auto &b : g_builds)
                if (b.folder == it->second) model = model_index(b.model);
        preview_voice(slot, model);
        mp6_costume_name_set(slot, model >= 0 ? g_models[model].name.c_str() : nullptr);
        mp6_costume_card_set(slot, model >= 0
            ? (root() / "models" / g_models[model].id / "card.bin").string().c_str() : nullptr);
        mp6_costume_icons_set(slot, model >= 0
            ? (root() / "models" / g_models[model].id / "faces.bin").string().c_str() : nullptr);
    }
}

namespace {
const bool g_syncHooked = (mp6_costume_sync_hook = [] { poll(); }, true);
}

int slot_count() { return kSlotCount; }
const Slot &slot(int index) { return kSlots[index]; }

bool building()
{
#ifdef _WIN32
    if (g_proc != nullptr && WaitForSingleObject(g_proc, 0) == WAIT_OBJECT_0) {
        DWORD code = 1;
        GetExitCodeProcess(g_proc, &code);
        CloseHandle(g_proc);
        g_proc = nullptr;
        if (code != 0) g_error = "Building " + g_buildModel + " failed (see mods/characters/*.building/build.log).";
        g_buildSlot = -1;
        g_haveStamps = false; // read what it wrote right away
        ++g_rev;
    }
    return g_proc != nullptr;
#else
    return false;
#endif
}

void poll()
{
    building();
    auto now = std::chrono::steady_clock::now();
    if (g_haveStamps && now < g_nextPoll) return;
    g_nextPoll = now + std::chrono::milliseconds(500);
    if (!g_haveStamps || stamp(root() / "library.txt") != g_libStamp || stamp(root() / "selection.txt") != g_selStamp) {
        reload();
    }
}

unsigned revision() { return g_rev; }

int model_count()
{
    poll();
    return int(g_models.size());
}
const std::string &model_id(int model) { return g_models[model].id; }
const std::string &model_name(int model) { return g_models[model].name; }

int model_base(int model)
{
    const Model &m = g_models[model];
    int s = slot_index(m.onlySlot.empty() ? m.base : m.onlySlot);
    return s >= 0 ? s : 0;
}
std::string model_preview(int model)
{
    std::error_code ec;
    fs::path p = root() / "models" / g_models[model].id / "preview.png";
    return fs::exists(p, ec) ? fs::absolute(p, ec).generic_string() : std::string();
}

std::string menu_art()
{
    std::error_code ec;
    return fs::absolute(root() / "ui", ec).generic_string();
}

int selected(int slot)
{
    poll();
    auto it = g_selection.find(kSlots[slot].id);
    if (it == g_selection.end()) return -1;
    for (auto &b : g_builds)
        if (b.folder == it->second) return model_index(b.model);
    return -1;
}

bool can_use(int model, int slot)
{
    if (model < 0 || model >= int(g_models.size())) return false;
    return g_models[model].onlySlot.empty() || g_models[model].onlySlot == kSlots[slot].id;
}

bool is_built(int model, int slot)
{
    poll();
    return find_build(model, slot) != nullptr;
}

Result choose(int slot, int model)
{
    poll();
    if (!can_use(model, slot)) return Result::Failed;
    if (const Build *b = find_build(model, slot)) {
        g_selection[kSlots[slot].id] = b->folder;
        ++g_rev;
        return save_selection() ? Result::Applied : Result::Failed;
    }
    if (building()) return Result::Busy;
    return start_build(slot, model) ? Result::Building : Result::Failed;
}

void stock(int slot)
{
    poll();
    if (g_selection.erase(kSlots[slot].id) > 0) {
        ++g_rev;
        save_selection();
    }
}

std::string value_text(int slot)
{
    poll();
    if (building() && g_buildSlot == slot) return g_buildModel + " (building…)";
    int m = selected(slot);
    if (m >= 0) return g_models[m].name;
    return g_selection.count(kSlots[slot].id) ? "Custom" : "Stock";
}

const std::string &last_error() { return g_error; }

std::string library_hint()
{
    poll();
    std::error_code ec;
    if (!fs::is_directory(root(), ec) || g_models.empty())
        return "No models yet. Add some with the picker window: py -3.13 porting/mkchar.py gui";
    return "";
}

} // namespace mp6::skins

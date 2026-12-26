/* [MP6 mod] Custom boards on the party results screen: the heading's board name is one picture per
 * MP6 board (mdpresult.bin file 77, 136x40 each), so a custom board's own name is lettered here
 * over its base board's plate, in that plate's colours. So is the big sign that Party Mode's menu shows
 * over "Do you want to continue the saved game?" (mdparty.bin files 30-35, 248x48). */
#include "ui.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#define STBTT_STATIC
#define STB_TRUETYPE_IMPLEMENTATION
#include "imstb_truetype.h"

/* Savestate carve-out, as every UI source has; after this file's own includes. */
#include "mp6_host_section.h"

namespace {

constexpr int PLATE_W = 136, PLATE_H = 40;
constexpr int SS = 4;                      /* lettering is drawn this much larger, then averaged */
constexpr int BIG_W = PLATE_W * SS, BIG_H = PLATE_H * SS;
constexpr int RIM = 4;                     /* the plate's two-colour rim */
constexpr float TEXT_W = 118.0f;           /* room for the lettering inside the rim */
constexpr float LINE_MAX = 25.0f, TWO_MAX = 18.0f;
constexpr float OUTLINE = 1.4f;

struct Rgb {
    int r, g, b;
};

/* RGB5A3 in 4x4 blocks, big-endian. */
uint8_t *Texel(uint8_t *data, int x, int y)
{
    return data + (((y / 4) * (PLATE_W / 4) + x / 4) * 16 + (y % 4) * 4 + x % 4) * 2;
}

int Alpha(uint16_t v) { return (v & 0x8000) ? 255 : ((v >> 12) & 7) * 255 / 7; }

Rgb Colour(uint16_t v)
{
    if (v & 0x8000) {
        int r = (v >> 10) & 31, g = (v >> 5) & 31, b = v & 31;
        return { (r << 3) | (r >> 2), (g << 3) | (g >> 2), (b << 3) | (b >> 2) };
    }
    return { ((v >> 8) & 15) * 17, ((v >> 4) & 15) * 17, (v & 15) * 17 };
}

uint16_t Opaque(Rgb c) { return (uint16_t)(0x8000 | ((c.r >> 3) << 10) | ((c.g >> 3) << 5) | (c.b >> 3)); }

int Distance(Rgb a, Rgb b) { return std::abs(a.r - b.r) + std::abs(a.g - b.g) + std::abs(a.b - b.b); }

Rgb Mix(Rgb a, Rgb b, float t)
{
    return { (int)(a.r + (b.r - a.r) * t), (int)(a.g + (b.g - a.g) * t), (int)(a.b + (b.b - a.b) * t) };
}

std::vector<int> Utf32(const std::string &s)
{
    std::vector<int> out;
    for (size_t i = 0; i < s.size();) {
        unsigned char c = (unsigned char)s[i++];
        int n = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0;
        int cp = n == 0 ? c : c & (0x3F >> n);
        for (; n > 0 && i < s.size(); n--) {
            cp = (cp << 6) | ((unsigned char)s[i++] & 0x3F);
        }
        out.push_back(cp);
    }
    return out;
}

/* The line's width in font units, kerned. */
int Width(const stbtt_fontinfo &font, const std::vector<int> &text)
{
    int width = 0;
    for (size_t i = 0; i < text.size(); i++) {
        int advance, bearing;
        stbtt_GetCodepointHMetrics(&font, text[i], &advance, &bearing);
        width += advance;
        if (i + 1 < text.size()) {
            width += stbtt_GetCodepointKernAdvance(&font, text[i], text[i + 1]);
        }
    }
    return width;
}

/* Coverage of one centred line into the large mask. size is in plate pixels, squeeze (<= 1)
 * narrows a name too long for the plate. */
void Line(const stbtt_fontinfo &font, const std::vector<int> &text, float size, float squeeze,
    float centreY, std::vector<uint8_t> &mask, const int wide = BIG_W, const int high = BIG_H)
{
    const float sy = stbtt_ScaleForPixelHeight(&font, size * SS);
    const float sx = sy * squeeze;
    int capX0, capY0, capX1, capY1;
    stbtt_GetCodepointBox(&font, 'H', &capX0, &capY0, &capX1, &capY1);
    const int baseline = (int)(centreY * SS + capY1 * sy * 0.5f);
    float pen = (wide - Width(font, text) * sx) * 0.5f;

    for (size_t i = 0; i < text.size(); i++) {
        int advance, bearing, w, h, xoff, yoff;
        stbtt_GetCodepointHMetrics(&font, text[i], &advance, &bearing);
        unsigned char *glyph = stbtt_GetCodepointBitmap(&font, sx, sy, text[i], &w, &h, &xoff, &yoff);
        for (int y = 0; glyph != nullptr && y < h; y++) {
            for (int x = 0; x < w; x++) {
                int px = (int)pen + xoff + x, py = baseline + yoff + y;
                if (px >= 0 && px < wide && py >= 0 && py < high) {
                    mask[py * wide + px] = std::max(mask[py * wide + px], glyph[y * w + x]);
                }
            }
        }
        stbtt_FreeBitmap(glyph, nullptr);
        pen += advance * sx;
        if (i + 1 < text.size()) {
            pen += stbtt_GetCodepointKernAdvance(&font, text[i], text[i + 1]) * sx;
        }
    }
}

bool FileRead(const std::string &path, std::vector<uint8_t> &out)
{
    FILE *f = std::fopen(path.c_str(), "rb");
    if (f == nullptr) {
        return false;
    }
    std::fseek(f, 0, SEEK_END);
    long n = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    out.resize(n > 0 ? (size_t)n : 0);
    bool ok = !out.empty() && std::fread(out.data(), 1, out.size(), f) == out.size();
    std::fclose(f);
    return ok;
}

} // namespace

/* plate: the first texel row of one 136x40 name picture inside its RGB5A3 bitmap (a whole number
 * of 4x4 blocks in). Returns 0 and leaves it alone if the font cannot be read. */
extern "C" int mp6_board_banner_paint(void *plate, const char *name)
{
    uint8_t *data = static_cast<uint8_t *>(plate);
    std::vector<uint8_t> file;
    stbtt_fontinfo font;

    if (!FileRead(mp6::ui::resource_path("fonts/TitanOne-Regular.ttf").string(), file) ||
        !stbtt_InitFont(&font, file.data(), 0)) {
        return 0;
    }

    uint16_t src[PLATE_H][PLATE_W];
    bool solid[PLATE_H][PLATE_W], inside[PLATE_H][PLATE_W];
    for (int y = 0; y < PLATE_H; y++) {
        for (int x = 0; x < PLATE_W; x++) {
            const uint8_t *t = Texel(data, x, y);
            src[y][x] = (uint16_t)((t[0] << 8) | t[1]);
            solid[y][x] = Alpha(src[y][x]) > 200;
        }
    }
    for (int y = 0; y < PLATE_H; y++) {
        for (int x = 0; x < PLATE_W; x++) {
            bool in = true;
            for (int dy = -RIM; dy <= RIM && in; dy++) {
                for (int dx = -RIM; dx <= RIM && in; dx++) {
                    int px = x + dx, py = y + dy;
                    if (dx * dx + dy * dy <= RIM * RIM) {
                        in = px >= 0 && px < PLATE_W && py >= 0 && py < PLATE_H && solid[py][px];
                    }
                }
            }
            inside[y][x] = in;
        }
    }

    /* The plate's own colours: its ground (the commonest inside), its old lettering's fill (the
     * commonest that stands out from the ground) and its outer rim. */
    std::vector<int> count(0x10000, 0);
    int ground = 0, fill = -1;
    for (int y = 0; y < PLATE_H; y++) {
        for (int x = 0; x < PLATE_W; x++) {
            if (inside[y][x] && ++count[src[y][x]] > count[ground]) {
                ground = src[y][x];
            }
        }
    }
    const Rgb back = Colour((uint16_t)ground);
    for (int v = 0; v < 0x10000; v++) {
        if (count[v] && Distance(Colour((uint16_t)v), back) > 48 && (fill < 0 || count[v] > count[fill])) {
            fill = v;
        }
    }
    Rgb rim = back, band = back; /* the outer line, and the pale band inside it */
    for (int x = 0; x + 2 < PLATE_W; x++) {
        if (solid[PLATE_H / 2][x]) {
            rim = Colour(src[PLATE_H / 2][x]);
            band = Colour(src[PLATE_H / 2][x + 2]);
            break;
        }
    }
    const Rgb face = fill < 0 ? Rgb{ 255, 255, 255 } : Colour((uint16_t)fill);

    /* One line if it fits well, else split at the space that makes the shorter lines. */
    std::string text = name;
    std::replace(text.begin(), text.end(), '\n', ' ');
    const float unit = stbtt_ScaleForPixelHeight(&font, 1.0f);
    std::vector<int> first = Utf32(text), second;
    float size = std::min(LINE_MAX, TEXT_W / (Width(font, first) * unit));
    if (size < TWO_MAX) {
        int best = 0;
        for (size_t at = text.find(' '); at != std::string::npos; at = text.find(' ', at + 1)) {
            std::vector<int> a = Utf32(text.substr(0, at)), b = Utf32(text.substr(at + 1));
            int longer = std::max(Width(font, a), Width(font, b));
            if (best == 0 || longer < best) {
                best = longer;
                first = a;
                second = b;
            }
        }
        if (best > 0) {
            size = std::min(TWO_MAX, TEXT_W / (best * unit));
        }
    }
    const float least = second.empty() ? 16.0f : 13.0f;
    float squeeze = 1.0f;
    if (size < least) { /* too long: narrow the letters rather than shrink them away */
        squeeze = size / least;
        size = least;
    }

    std::vector<uint8_t> glyphs(BIG_W * BIG_H, 0), edge(BIG_W * BIG_H, 0);
    if (second.empty()) {
        Line(font, first, size, squeeze, PLATE_H * 0.5f, glyphs);
    } else {
        Line(font, first, size, squeeze, 12.5f, glyphs);
        Line(font, second, size, squeeze, 27.0f, glyphs);
    }
    const int reach = (int)(OUTLINE * SS);
    for (int y = 0; y < BIG_H; y++) {
        for (int x = 0; x < BIG_W; x++) {
            if (glyphs[y * BIG_W + x] < 128) {
                continue;
            }
            for (int dy = -reach; dy <= reach; dy++) {
                for (int dx = -reach; dx <= reach; dx++) {
                    int px = x + dx, py = y + dy;
                    if (dx * dx + dy * dy <= reach * reach && px >= 0 && px < BIG_W && py >= 0 && py < BIG_H) {
                        edge[py * BIG_W + px] = 1;
                    }
                }
            }
        }
    }

    for (int y = 0; y < PLATE_H; y++) {
        for (int x = 0; x < PLATE_W; x++) {
            if (!inside[y][x]) {
                /* The old lettering reaches into the pale band here and there: lay it again,
                 * keeping the two pixels at the edge. */
                bool deep = solid[y][x];
                for (int dy = -2; dy <= 2 && deep; dy++) {
                    for (int dx = -2; dx <= 2 && deep; dx++) {
                        int px = x + dx, py = y + dy;
                        deep = std::abs(dx) + std::abs(dy) > 2 ||
                            (px >= 0 && px < PLATE_W && py >= 0 && py < PLATE_H && solid[py][px]);
                    }
                }
                if (deep) {
                    uint16_t v = Opaque(band);
                    uint8_t *t = Texel(data, x, y);
                    t[0] = (uint8_t)(v >> 8);
                    t[1] = (uint8_t)v;
                }
                continue;
            }
            int r = 0, g = 0, b = 0;
            for (int j = 0; j < SS; j++) {
                for (int i = 0; i < SS; i++) {
                    int at = (y * SS + j) * BIG_W + x * SS + i;
                    Rgb c = edge[at] ? rim : back;
                    c = Mix(c, face, glyphs[at] / 255.0f);
                    r += c.r;
                    g += c.g;
                    b += c.b;
                }
            }
            uint16_t v = Opaque({ r / (SS * SS), g / (SS * SS), b / (SS * SS) });
            uint8_t *t = Texel(data, x, y);
            t[0] = (uint8_t)(v >> 8);
            t[1] = (uint8_t)v;
        }
    }
    return 1;
}

/* The menu's sign: a whole w x h RGB5A3 picture. Where its old lettering was becomes its ground, and the name goes there
 * in the old letters' fill and outline. */
extern "C" int mp6_board_sign_paint(void *sign, int w, int h, const char *name)
{
    uint8_t *data = static_cast<uint8_t *>(sign);
    std::vector<uint8_t> file;
    stbtt_fontinfo font;
    auto texel = [&](int x, int y) { return data + ((y / 4 * (w / 4) + x / 4) * 16 + y % 4 * 4 + x % 4) * 2; };

    if (w % 4 != 0 || h % 4 != 0 || !FileRead(mp6::ui::resource_path("fonts/TitanOne-Regular.ttf").string(), file) ||
        !stbtt_InitFont(&font, file.data(), 0)) {
        return 0;
    }
    /* Colours, in steps of 32 so that shades of one count together: the ground, what stands out most from it (the
     * letters), and what stands out from both (their outline). */
    std::vector<int> count(4096, 0);
    std::vector<Rgb> sum(4096, Rgb{ 0, 0, 0 });
    auto bin = [](Rgb c) { return (c.r >> 5) << 8 | (c.g >> 5) << 4 | (c.b >> 5); };
    for (int y = h / 4; y < h * 3 / 4; y++) {
        for (int x = w / 8; x < w * 7 / 8; x++) {
            const uint8_t *p = texel(x, y);
            uint16_t v = (uint16_t)(p[0] << 8 | p[1]);
            if (Alpha(v) > 200) {
                Rgb c = Colour(v);
                int k = bin(c);
                count[k]++;
                sum[k] = { sum[k].r + c.r, sum[k].g + c.g, sum[k].b + c.b };
            }
        }
    }
    auto shade = [&](int k) { return Rgb{ sum[k].r / count[k], sum[k].g / count[k], sum[k].b / count[k] }; };
    int ground = 0, fill = -1, line = -1;
    for (int k = 1; k < 4096; k++) ground = count[k] > count[ground] ? k : ground;
    if (count[ground] == 0) {
        return 0;
    }
    const Rgb back = shade(ground);
    for (int k = 0; k < 4096; k++) {
        if (count[k] && Distance(shade(k), back) > 120 && (fill < 0 || count[k] > count[fill])) fill = k;
    }
    if (fill < 0) {
        return 0;
    }
    for (int k = 0; k < 4096; k++) {
        if (count[k] && Distance(shade(k), back) > 120 && Distance(shade(k), shade(fill)) > 120 && (line < 0 || count[k] > count[line])) line = k;
    }
    const Rgb face = shade(fill), rim = line < 0 ? back : shade(line);

    int x0 = w, y0 = h, x1 = 0, y1 = 0;
    for (int y = 3; y < h - 3; y++) {
        for (int x = w / 12; x < w * 11 / 12; x++) {
            const uint8_t *p = texel(x, y);
            Rgb c = Colour((uint16_t)(p[0] << 8 | p[1]));
            if (Distance(c, face) < 40 || (line >= 0 && Distance(c, rim) < 40)) {
                x0 = std::min(x0, x), x1 = std::max(x1, x), y0 = std::min(y0, y), y1 = std::max(y1, y);
            }
        }
    }
    x0 = std::max(x0 - 2, 0), y0 = std::max(y0 - 2, 0), x1 = std::min(x1 + 2, w - 1), y1 = std::min(y1 + 2, h - 1);

    const std::vector<int> text = Utf32(name);
    const float unit = stbtt_ScaleForPixelHeight(&font, 1.0f), room = w * 0.78f;
    const float size = std::min(h * 0.72f, std::max(h * 0.45f, room / (Width(font, text) * unit)));
    const float squeeze = std::min(1.0f, room / (Width(font, text) * unit * size));
    const int bigW = w * SS, bigH = h * SS, reach = 2 * SS + SS / 2;
    std::vector<uint8_t> glyphs(bigW * bigH, 0), edge(bigW * bigH, 0);
    Line(font, text, size, squeeze, h * 0.5f, glyphs, bigW, bigH);
    for (int y = 0; y < bigH; y++) {
        for (int x = 0; x < bigW; x++) {
            if (glyphs[y * bigW + x] < 128) continue;
            for (int dy = -reach; dy <= reach; dy++) {
                for (int dx = -reach; dx <= reach; dx++) {
                    int px = x + dx, py = y + dy;
                    if (dx * dx + dy * dy <= reach * reach && px >= 0 && px < bigW && py >= 0 && py < bigH) edge[py * bigW + px] = 1;
                }
            }
        }
    }
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            uint8_t *p = texel(x, y);
            const uint16_t was = (uint16_t)(p[0] << 8 | p[1]);
            if (Alpha(was) <= 200) continue;
            const Rgb under = x >= x0 && x <= x1 && y >= y0 && y <= y1 ? back : Colour(was);
            int r = 0, g = 0, b = 0;
            for (int at = 0; at < SS * SS; at++) {
                const int q = (y * SS + at / SS) * bigW + x * SS + at % SS;
                const Rgb c = Mix(edge[q] ? rim : under, face, glyphs[q] / 255.0f);
                r += c.r, g += c.g, b += c.b;
            }
            const uint16_t v = Opaque({ r / (SS * SS), g / (SS * SS), b / (SS * SS) });
            p[0] = (uint8_t)(v >> 8);
            p[1] = (uint8_t)v;
        }
    }
    return 1;
}

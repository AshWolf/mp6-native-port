/* Button pictures for the controller player 1 is holding. The game draws the
 * GameCube's buttons inside its message text; these stand in for them, each
 * showing the button that is bound to that action right now. All art here is
 * drawn by code. The GameCube controller keeps the game's own pictures.
 *
 * window.c (compat patch) asks for one picture per icon bitmap and gets GX
 * RGB5A3 texels back, or nullptr for "keep the original". */

#include "controller_style.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>

#include "mp6_host_section.h" /* drawn textures and a setting, not game state */

namespace {

using mp6::ui::ControllerStyle;

enum Glyph {
    A, B, X, Y, Cross, Circle, Square, Triangle,
    LB, RB, LT, RT, L1, R1, L2, R2, L, R, ZL, ZR, LS, RS, Plus,
    /* One of the four face buttons lit, in SDL's order. */
    AtSouth, AtEast, AtWest, AtNorth,
    GlyphCount
};

struct Colour { float r, g, b; };
constexpr Colour kWhite { 245, 245, 245 };
constexpr Colour kDark { 45, 45, 48 };

struct Segment { float x0, y0, x1, y1; };

/* Letters on a 4 x 6 grid, as line segments. */
int letter(char c, Segment *out)
{
    const auto put = [out](std::initializer_list<Segment> list) {
        std::copy(list.begin(), list.end(), out);
        return static_cast<int>(list.size());
    };
    switch (c) {
    case 'A': return put({ { 0, 6, 2, 0 }, { 2, 0, 4, 6 }, { 1, 4, 3, 4 } });
    case 'B': return put({ { 0, 0, 0, 6 }, { 0, 0, 3, 0 }, { 3, 0, 4, 1 }, { 4, 1, 4, 2 }, { 4, 2, 3, 3 },
        { 0, 3, 3, 3 }, { 3, 3, 4, 4 }, { 4, 4, 4, 5 }, { 4, 5, 3, 6 }, { 3, 6, 0, 6 } });
    case 'X': return put({ { 0, 0, 4, 6 }, { 4, 0, 0, 6 } });
    case 'Y': return put({ { 0, 0, 2, 3 }, { 4, 0, 2, 3 }, { 2, 3, 2, 6 } });
    case 'L': return put({ { 0, 0, 0, 6 }, { 0, 6, 4, 6 } });
    case 'R': return put({ { 0, 0, 0, 6 }, { 0, 0, 3, 0 }, { 3, 0, 4, 1 }, { 4, 1, 4, 2 }, { 4, 2, 3, 3 },
        { 3, 3, 0, 3 }, { 2, 3, 4, 6 } });
    case 'T': return put({ { 0, 0, 4, 0 }, { 2, 0, 2, 6 } });
    case 'Z': return put({ { 0, 0, 4, 0 }, { 4, 0, 0, 6 }, { 0, 6, 4, 6 } });
    case 'S': return put({ { 4, 0, 1, 0 }, { 1, 0, 0, 1 }, { 0, 1, 0, 2 }, { 0, 2, 1, 3 }, { 1, 3, 3, 3 },
        { 3, 3, 4, 4 }, { 4, 4, 4, 5 }, { 4, 5, 3, 6 }, { 3, 6, 0, 6 } });
    case '1': return put({ { 1, 1, 2, 0 }, { 2, 0, 2, 6 }, { 1, 6, 3, 6 } });
    case '2': return put({ { 0, 1, 1, 0 }, { 1, 0, 3, 0 }, { 3, 0, 4, 1 }, { 4, 1, 4, 2 }, { 4, 2, 0, 6 },
        { 0, 6, 4, 6 } });
    case '+': return put({ { 0, 3, 4, 3 }, { 2, 1, 2, 5 } });
    default: return 0;
    }
}

float distance_to(const Segment &s, float x, float y)
{
    const float dx = s.x1 - s.x0, dy = s.y1 - s.y0;
    const float length = dx * dx + dy * dy;
    const float t = length > 0 ? std::clamp(((x - s.x0) * dx + (y - s.y0) * dy) / length, 0.0f, 1.0f) : 0.0f;
    return std::hypot(x - s.x0 - t * dx, y - s.y0 - t * dy);
}

struct Look {
    const char *text; /* nullptr for a PlayStation shape */
    Colour body, ink;
    bool shoulder;
};

Look look_of(Glyph glyph, ControllerStyle style)
{
    if (glyph >= AtSouth) return { nullptr, kDark, kWhite, false }; /* drawn on its own */
    const bool xbox = style == ControllerStyle::Xbox;
    switch (glyph) {
    case A: return { "A", xbox ? Colour { 60, 160, 60 } : kDark, kWhite, false };
    case B: return { "B", xbox ? Colour { 205, 50, 45 } : kDark, kWhite, false };
    case X: return { "X", xbox ? Colour { 40, 105, 205 } : kDark, kWhite, false };
    case Y: return { "Y", xbox ? Colour { 225, 170, 20 } : kDark, kWhite, false };
    case Cross: return { nullptr, kDark, { 130, 170, 255 }, false };
    case Circle: return { nullptr, kDark, { 255, 105, 105 }, false };
    case Square: return { nullptr, kDark, { 240, 140, 210 }, false };
    case Triangle: return { nullptr, kDark, { 80, 215, 165 }, false };
    default: break;
    }
    static constexpr const char *names[] = { "LB", "RB", "LT", "RT", "L1", "R1", "L2", "R2",
                                             "L", "R", "ZL", "ZR", "LS", "RS", "+" };
    return { names[glyph - LB], kDark, kWhite, glyph < LS };
}

/* Distance from (x, y), relative to the button's centre, to the symbol's line. */
float symbol_distance(Glyph glyph, const Look &look, float x, float y)
{
    float best = 1000.0f;
    if (!look.text) {
        constexpr float r = 5.0f;
        if (glyph == Circle) return std::fabs(std::hypot(x, y) - r);
        const Segment cross[] = { { -4, -4, 4, 4 }, { 4, -4, -4, 4 } };
        const Segment square[] = { { -4.5f, -4.5f, 4.5f, -4.5f }, { 4.5f, -4.5f, 4.5f, 4.5f },
            { 4.5f, 4.5f, -4.5f, 4.5f }, { -4.5f, 4.5f, -4.5f, -4.5f } };
        const Segment triangle[] = { { 0, -5.5f, 5, 3.5f }, { 5, 3.5f, -5, 3.5f }, { -5, 3.5f, 0, -5.5f } };
        if (glyph == Cross) {
            for (const Segment &s : cross) best = std::min(best, distance_to(s, x, y));
        } else if (glyph == Square) {
            for (const Segment &s : square) best = std::min(best, distance_to(s, x, y));
        } else {
            for (const Segment &s : triangle) best = std::min(best, distance_to(s, x, y));
        }
        return best;
    }

    const int count = look.text[1] ? 2 : 1;
    const float scale = count == 1 ? 1.9f : 1.45f;
    const float width = count * 4 * scale + (count - 1) * 2.4f;
    for (int i = 0; i < count; ++i) {
        Segment parts[12];
        const int used = letter(look.text[i], parts);
        const float left = -width / 2 + i * (4 * scale + 2.4f);
        for (int k = 0; k < used; ++k) {
            const Segment s { left + parts[k].x0 * scale, (parts[k].y0 - 3) * scale,
                              left + parts[k].x1 * scale, (parts[k].y1 - 3) * scale };
            best = std::min(best, distance_to(s, x, y));
        }
    }
    return best;
}

/* The four face buttons as a diamond, with one of them lit. */
bool sample_position(Glyph glyph, float x, float y, Colour &out)
{
    static constexpr float at[4][2] = { { 0, 7 }, { 7, 0 }, { -7, 0 }, { 0, -7 } };
    for (int i = 0; i < 4; ++i) {
        const float d = std::hypot(x - at[i][0], y - at[i][1]);
        if (d > 4.9f) continue;
        const bool lit = i == glyph - AtSouth;
        /* As the Switch shows it: the button to press is solid, the others
         * hollow. The solid one keeps a light rim for dark windows. */
        out = lit ? (d > 4.1f ? kWhite : kDark) : (d > 3.5f ? kDark : kWhite);
        return true;
    }
    return false;
}

/* One sample of the picture: false outside the button. */
bool sample(Glyph glyph, const Look &look, float x, float y, float halfWidth, Colour &out)
{
    if (glyph >= AtSouth) return sample_position(glyph, x, y, out);
    float edge; /* distance inside the outline, negative outside */
    const bool flat = look.body.r == kDark.r; /* everything but the Xbox colours */
    if (look.shoulder && flat) {
        /* L and ZL round off at the top left, R and ZR at the top right. */
        const bool left = glyph == L || glyph == ZL || glyph == L1 || glyph == L2 || glyph == LB || glyph == LT;
        const float halfHeight = (glyph == L || glyph == R) ? 8.5f : 9.5f;
        const bool outer = y < 0 && (left ? x < 0 : x > 0);
        const float corner = outer ? 7.5f : 2.0f;
        const float qx = std::fabs(x) - (halfWidth - corner), qy = std::fabs(y) - (halfHeight - corner);
        edge = corner - std::hypot(std::max(qx, 0.0f), std::max(qy, 0.0f)) - std::min(std::max(qx, qy), 0.0f);
    } else if (look.shoulder) {
        constexpr float halfHeight = 8.5f, corner = 5.0f;
        const float qx = std::fabs(x) - (halfWidth - corner), qy = std::fabs(y) - (halfHeight - corner);
        edge = corner - std::hypot(std::max(qx, 0.0f), std::max(qy, 0.0f)) - std::min(std::max(qx, qy), 0.0f);
    } else {
        edge = 11.5f - std::hypot(x, y);
    }
    if (edge < 0) return false;
    if (edge < (flat ? 0.8f : 1.3f)) {
        out = flat ? Colour { 225, 226, 230 } : Colour { 20, 22, 28 };
        return true;
    }
    const float light = flat ? 1.0f : 1.0f - y / 28.0f; /* lit from above */
    out = { std::min(look.body.r * light, 255.0f), std::min(look.body.g * light, 255.0f),
            std::min(look.body.b * light, 255.0f) };
    if (symbol_distance(glyph, look, x, y) < (look.text && look.text[1] ? 1.05f : 1.3f)) out = look.ink;
    return true;
}

constexpr int kHeight = 24, kNarrow = 24, kWide = 30, kStride = 32;
constexpr int kBytes = kStride * kHeight * 2;
constexpr int kStyles = 2; /* the Xbox colours, and dark for everything else */

alignas(32) uint8_t sTextures[kStyles][GlyphCount][2][kBytes];
bool sDrawn = false;
bool sPositions = false; /* Settings > Controls > Button Icons */

void draw(uint8_t *texels, Glyph glyph, ControllerStyle style, int width)
{
    const Look look = look_of(glyph, style);
    const float halfWidth = width / 2.0f - 0.5f;
    for (int y = 0; y < kHeight; ++y) {
        for (int x = 0; x < width; ++x) {
            float r = 0, g = 0, b = 0;
            int hits = 0;
            for (int s = 0; s < 16; ++s) {
                Colour c;
                if (sample(glyph, look, x + (s % 4 + 0.5f) / 4 - width / 2.0f,
                           y + (s / 4 + 0.5f) / 4 - kHeight / 2.0f, halfWidth, c)) {
                    r += c.r, g += c.g, b += c.b, ++hits;
                }
            }
            if (!hits) continue;
            const int ir = static_cast<int>(r / hits), ig = static_cast<int>(g / hits),
                      ib = static_cast<int>(b / hits), alpha = hits * 7 / 16;
            const uint16_t texel = hits == 16
                ? static_cast<uint16_t>(0x8000 | (ir >> 3) << 10 | (ig >> 3) << 5 | ib >> 3)
                : static_cast<uint16_t>(alpha << 12 | (ir >> 4) << 8 | (ig >> 4) << 4 | ib >> 4);
            /* GX stores 16-bit textures as big-endian 4 x 4 tiles. */
            const int paddedWidth = (width + 3) & ~3;
            const int at = ((y / 4) * (paddedWidth / 4) + x / 4) * 32 + ((y % 4) * 4 + x % 4) * 2;
            texels[at] = static_cast<uint8_t>(texel >> 8);
            texels[at + 1] = static_cast<uint8_t>(texel);
        }
    }
}

Glyph glyph_for(SDL_Gamepad *gamepad, ControllerStyle style, PADButton target)
{
    const bool ps = style == ControllerStyle::PlayStation, nintendo = style == ControllerStyle::Nintendo;
    u32 count = 0;
    const PADButtonMapping *mappings = PADGetButtonMappings(0, &count);
    u32 native = PAD_NATIVE_BUTTON_INVALID;
    for (u32 i = 0; mappings && i < count; ++i) {
        if (mappings[i].padButton == target) native = mappings[i].nativeButton;
    }
    if (native == PAD_NATIVE_BUTTON_INVALID) { /* L and R: the analog triggers */
        if (target == PAD_TRIGGER_L) return ps ? L2 : nintendo ? ZL : LT;
        if (target == PAD_TRIGGER_R) return ps ? R2 : nintendo ? ZR : RT;
        return GlyphCount;
    }
    const auto button = static_cast<SDL_GamepadButton>(native);
    if (sPositions && button >= SDL_GAMEPAD_BUTTON_SOUTH && button <= SDL_GAMEPAD_BUTTON_NORTH)
        return static_cast<Glyph>(AtSouth + (button - SDL_GAMEPAD_BUTTON_SOUTH));
    switch (SDL_GetGamepadButtonLabel(gamepad, button)) {
    case SDL_GAMEPAD_BUTTON_LABEL_A: return A;
    case SDL_GAMEPAD_BUTTON_LABEL_B: return B;
    case SDL_GAMEPAD_BUTTON_LABEL_X: return X;
    case SDL_GAMEPAD_BUTTON_LABEL_Y: return Y;
    case SDL_GAMEPAD_BUTTON_LABEL_CROSS: return Cross;
    case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE: return Circle;
    case SDL_GAMEPAD_BUTTON_LABEL_SQUARE: return Square;
    case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE: return Triangle;
    default: break;
    }
    switch (button) {
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return ps ? L1 : nintendo ? L : LB;
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return ps ? R1 : nintendo ? R : RB;
    case SDL_GAMEPAD_BUTTON_LEFT_STICK: return LS;
    case SDL_GAMEPAD_BUTTON_RIGHT_STICK: return RS;
    case SDL_GAMEPAD_BUTTON_START: return Plus;
    default: return GlyphCount;
    }
}

} // namespace

extern "C" void mp6_button_icons_set_positions(int positions)
{
    sPositions = positions != 0;
}

/* `bitmap` is the index inside win.bin's icon animation. */
extern "C" const void *mp6_button_icon(int bitmap, int width, int height)
{
    PADButton target;
    switch (bitmap) {
    case 2: target = PAD_BUTTON_A; break;
    case 3: target = PAD_BUTTON_B; break;
    case 4: target = PAD_BUTTON_X; break;
    case 5: target = PAD_BUTTON_Y; break;
    case 6: case 7: target = PAD_TRIGGER_R; break;
    case 8: case 9: target = PAD_TRIGGER_L; break;
    case 11: target = PAD_TRIGGER_Z; break;
    default: return nullptr;
    }
    if (height != kHeight || (width != kNarrow && width != kWide)) return nullptr;

    SDL_Gamepad *gamepad = mp6::ui::player_gamepad(0);
    if (!gamepad) return nullptr;
    const ControllerStyle style = mp6::ui::controller_style(gamepad);
    if (style == ControllerStyle::GameCube) return nullptr;
    const Glyph glyph = glyph_for(gamepad, style, target);
    if (glyph == GlyphCount) return nullptr;

    if (!sDrawn) {
        for (int s = 0; s < kStyles; ++s) {
            for (int g = 0; g < GlyphCount; ++g) {
                const auto as = s == 0 ? ControllerStyle::Xbox : ControllerStyle::Nintendo;
                draw(sTextures[s][g][0], static_cast<Glyph>(g), as, kNarrow);
                draw(sTextures[s][g][1], static_cast<Glyph>(g), as, kWide);
            }
        }
        sDrawn = true;
    }
    return sTextures[style == ControllerStyle::Xbox ? 0 : 1][glyph][width == kWide];
}

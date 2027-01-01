/* Which family of controller a player is holding, and what it calls its
 * buttons. SDL names buttons by position (south, east...); the printed label
 * depends on the controller. */
#pragma once

#include <SDL3/SDL_gamepad.h>
#include <dolphin/types.h>
#include <dolphin/pad.h>

namespace mp6::ui {

enum class ControllerStyle { Xbox, PlayStation, Nintendo, GameCube };

inline SDL_Gamepad *player_gamepad(unsigned port)
{
    const s32 index = PADGetIndexForPort(port);
    return index < 0 ? nullptr : PADGetSDLGamepadForIndex(static_cast<u32>(index));
}

inline ControllerStyle controller_style(SDL_Gamepad *gamepad)
{
    switch (SDL_GetGamepadType(gamepad)) {
    case SDL_GAMEPAD_TYPE_PS3:
    case SDL_GAMEPAD_TYPE_PS4:
    case SDL_GAMEPAD_TYPE_PS5:
        return ControllerStyle::PlayStation;
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR:
        /* The Switch Online GameCube controller reports as a Pro Controller. */
        return SDL_GetGamepadProduct(gamepad) == 0x2073 ? ControllerStyle::GameCube : ControllerStyle::Nintendo;
    case SDL_GAMEPAD_TYPE_GAMECUBE:
        return ControllerStyle::GameCube;
    default:
        return ControllerStyle::Xbox;
    }
}

/* The name printed on this controller for one of SDL's buttons. */
inline const char *native_button_label(SDL_Gamepad *gamepad, u32 button)
{
    if (button == PAD_NATIVE_BUTTON_INVALID) return nullptr;
    const auto native = static_cast<SDL_GamepadButton>(button);
    switch (SDL_GetGamepadButtonLabel(gamepad, native)) {
    case SDL_GAMEPAD_BUTTON_LABEL_A: return "A";
    case SDL_GAMEPAD_BUTTON_LABEL_B: return "B";
    case SDL_GAMEPAD_BUTTON_LABEL_X: return "X";
    case SDL_GAMEPAD_BUTTON_LABEL_Y: return "Y";
    case SDL_GAMEPAD_BUTTON_LABEL_CROSS: return "Cross";
    case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE: return "Circle";
    case SDL_GAMEPAD_BUTTON_LABEL_SQUARE: return "Square";
    case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE: return "Triangle";
    default: break;
    }
    const ControllerStyle style = controller_style(gamepad);
    const bool ps = style == ControllerStyle::PlayStation;
    const bool nintendo = style == ControllerStyle::Nintendo;
    switch (native) {
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return ps ? "L1" : nintendo ? "L" : "LB";
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return ps ? "R1" : nintendo ? "R" : style == ControllerStyle::GameCube ? "Z" : "RB";
    case SDL_GAMEPAD_BUTTON_LEFT_STICK: return "Left Stick Click";
    case SDL_GAMEPAD_BUTTON_RIGHT_STICK: return "Right Stick Click";
    case SDL_GAMEPAD_BUTTON_START: return ps ? "Options" : nintendo ? "Plus" : style == ControllerStyle::Xbox ? "Menu" : "Start";
    default: return "Other Button";
    }
}

} // namespace mp6::ui

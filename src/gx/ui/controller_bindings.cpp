/* Settings > Controls > Button Remapping. Aurora keeps one button table per
 * controller and saves it beside the preferences; these rows edit that table. */

#include "controller_bindings.hpp"

#include "controller_style.hpp"
#include "launcher_state.hpp"
#include "pane.hpp"

#include <array>
#include <string>

#include "mp6_host_section.h" /* UI state, not game state */

namespace mp6::ui {
namespace {

    /* Which player's controller the rows below edit. */
    u32 sPlayer = 0;
    /* Bumped by every change the preferences file does not see, so the page reprints. */
    unsigned sRevision = 0;

    struct Target {
        const char *row;
        PADButton button;
    };
    constexpr std::array<Target, 8> kTargets { {
        { "Game A", PAD_BUTTON_A },
        { "Game B", PAD_BUTTON_B },
        { "Game X", PAD_BUTTON_X },
        { "Game Y", PAD_BUTTON_Y },
        { "Game Z", PAD_TRIGGER_Z },
        { "Game L", PAD_TRIGGER_L },
        { "Game R", PAD_TRIGGER_R },
        { "Game Start", PAD_BUTTON_START },
    } };

    constexpr std::array<SDL_GamepadButton, 9> kSources { {
        SDL_GAMEPAD_BUTTON_SOUTH,
        SDL_GAMEPAD_BUTTON_EAST,
        SDL_GAMEPAD_BUTTON_WEST,
        SDL_GAMEPAD_BUTTON_NORTH,
        SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,
        SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,
        SDL_GAMEPAD_BUTTON_LEFT_STICK,
        SDL_GAMEPAD_BUTTON_RIGHT_STICK,
        SDL_GAMEPAD_BUTTON_START,
    } };

    PADButtonMapping *mapping_for(PADButton target)
    {
        u32 count = 0;
        PADButtonMapping *mappings = PADGetButtonMappings(sPlayer, &count);
        for (u32 i = 0; mappings && i < count; ++i) {
            if (mappings[i].padButton == target) return &mappings[i];
        }
        return nullptr;
    }

    bool is_trigger(PADButton target) { return target == PAD_TRIGGER_L || target == PAD_TRIGGER_R; }

    std::string current_label(PADButton target)
    {
        SDL_Gamepad *gamepad = player_gamepad(sPlayer);
        const PADButtonMapping *mapping = gamepad ? mapping_for(target) : nullptr;
        if (!mapping) return "-";
        const char *label = native_button_label(gamepad, mapping->nativeButton);
        if (label) return label;
        /* L and R also follow the analog triggers, which need no button. */
        return is_trigger(target) ? "Trigger" : "Not Set";
    }

    /* Give `target` the button `native`. Whatever had it takes target's old
     * button, so no press ever means two things. */
    void assign(PADButton target, u32 native)
    {
        PADButtonMapping *mine = mapping_for(target);
        if (!mine) return;
        const u32 previous = mine->nativeButton;
        if (native != PAD_NATIVE_BUTTON_INVALID) {
            u32 count = 0;
            PADButtonMapping *mappings = PADGetButtonMappings(sPlayer, &count);
            for (u32 i = 0; i < count; ++i) {
                if (mappings[i].padButton != target && mappings[i].nativeButton == native)
                    PADSetButtonMapping(sPlayer, { previous, mappings[i].padButton });
            }
        }
        PADSetButtonMapping(sPlayer, { native, target });
        PADSerializeMappings();
        ++sRevision;
    }

    bool no_controller() { return player_gamepad(sPlayer) == nullptr; }

} // namespace

unsigned controller_bindings_revision() { return sRevision; }

void add_controller_bindings(Pane &list)
{
    list.add_section("Button Icons");
    list.register_control(list.add_select_button({
                              .key = "Icon Style",
                              .getValue = [] { return Rml::String { cfg().iconPositions ? "Positions" : "Lettering" }; },
                              .isModified = [] { return cfg().iconPositions != 0; },
                          }),
        [](SettingDetails &details) {
            for (const bool positions : { false, true }) {
                details.add_choice({
                    .text = positions ? "Positions" : "Lettering",
                    .isSelected = [positions] { return (cfg().iconPositions != 0) == positions; },
                    .isDefault = !positions,
                    .apply = [positions] {
                        cfg().iconPositions = positions ? 1 : 0;
                        cfg_save();
                    },
                });
            }
            details.add_text("Lettering: your buttons' names. Positions: which of four to press.");
        });

    list.add_section("Button Remapping");

    static const char *const players[] = { "Player 1", "Player 2", "Player 3", "Player 4" };
    list.register_control(list.add_select_button({
                              .key = "Remap",
                              .getValue = [] { return Rml::String { players[sPlayer] }; },
                          }),
        [](SettingDetails &details) {
            for (u32 port = 0; port < PAD_MAX_CONTROLLERS; ++port) {
                details.add_choice({
                    .text = players[port],
                    .isSelected = [port] { return sPlayer == port; },
                    .isDefault = port == 0,
                    .apply = [port] { sPlayer = port, ++sRevision; },
                });
            }
            details.add_text("Choose whose controller the rows below change. Each kind of "
                             "controller remembers its own buttons.");
        });

    for (const Target &target : kTargets) {
        list.register_control(list.add_select_button({
                                  .key = target.row,
                                  .getValue = [button = target.button] { return Rml::String { current_label(button) }; },
                                  .isDisabled = [] { return no_controller(); },
                              }),
            [button = target.button](SettingDetails &details) {
                SDL_Gamepad *gamepad = player_gamepad(sPlayer);
                if (!gamepad) {
                    details.add_text("Connect a controller for this player to change its buttons.");
                    return;
                }
                const auto add = [&details, button](const char *text, u32 native) {
                    details.add_choice({
                        .text = text,
                        .isSelected = [button, native] {
                            const PADButtonMapping *mapping = mapping_for(button);
                            return mapping && mapping->nativeButton == native;
                        },
                        .apply = [button, native] { assign(button, native); },
                    });
                };
                if (is_trigger(button)) add("Trigger", PAD_NATIVE_BUTTON_INVALID);
                for (const SDL_GamepadButton source : kSources) {
                    if (SDL_GamepadHasButton(gamepad, source))
                        add(native_button_label(gamepad, source), static_cast<u32>(source));
                }
                details.add_text("The button on your controller that does this in the game. "
                                 "If another action already uses it, the two trade places.");
            });
    }

    auto &restore = list.add_button("Restore Default Buttons");
    list.register_control(restore.on_pressed([] {
        if (no_controller()) return;
        PADRestoreDefaultMapping(sPlayer);
        PADSerializeMappings();
        ++sRevision;
    }),
        [](SettingDetails &details) {
            details.add_text("Put this player's controller back to its original buttons.");
        });
}

} // namespace mp6::ui

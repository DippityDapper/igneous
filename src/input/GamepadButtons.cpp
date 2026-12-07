#include "igneous/input/GamepadButtons.hpp"

#include <cstring>

namespace Engine
{
    namespace
    {
        struct GamepadButtonName
        {
            const char* name;
            GamepadButtons button;
        };

        constexpr GamepadButtonName kGamepadButtonNames[] = {
            {"none", GamepadButtons::None},
            {"south", GamepadButtons::South},
            {"east", GamepadButtons::East},
            {"west", GamepadButtons::West},
            {"north", GamepadButtons::North},
            {"back", GamepadButtons::Back},
            {"guide", GamepadButtons::Guide},
            {"start", GamepadButtons::Start},
            {"left_stick", GamepadButtons::LeftStick},
            {"right_stick", GamepadButtons::RightStick},
            {"left_shoulder", GamepadButtons::LeftShoulder},
            {"right_shoulder", GamepadButtons::RightShoulder},
            {"dpad_up", GamepadButtons::DpadUp},
            {"dpad_down", GamepadButtons::DpadDown},
            {"dpad_left", GamepadButtons::DpadLeft},
            {"dpad_right", GamepadButtons::DpadRight},
            {"misc1", GamepadButtons::Misc1},
            {"paddle1", GamepadButtons::Paddle1},
            {"paddle2", GamepadButtons::Paddle2},
            {"paddle3", GamepadButtons::Paddle3},
            {"paddle4", GamepadButtons::Paddle4},
            {"touchpad", GamepadButtons::Touchpad},
            {"misc2", GamepadButtons::Misc2},
            {"misc3", GamepadButtons::Misc3},
            {"misc4", GamepadButtons::Misc4},
            {"misc5", GamepadButtons::Misc5},
            {"misc6", GamepadButtons::Misc6},
            // Aliases for the common face-button layouts SDL's South/East/West/North abstract over.
            {"cross", GamepadButtons::South},
            {"circle", GamepadButtons::East},
            {"square", GamepadButtons::West},
            {"triangle", GamepadButtons::North},
        };
    }

    const char* GamepadButtonsToString(GamepadButtons button)
    {
        for (const GamepadButtonName& entry: kGamepadButtonNames)
        {
            if (entry.button == button)
                return entry.name;
        }
        return "none";
    }

    bool GamepadButtonsFromString(const char* name, GamepadButtons& outButton)
    {
        if (!name)
            return false;

        for (const GamepadButtonName& entry: kGamepadButtonNames)
        {
            if (std::strcmp(name, entry.name) == 0)
            {
                outButton = entry.button;
                return true;
            }
        }
        return false;
    }
}

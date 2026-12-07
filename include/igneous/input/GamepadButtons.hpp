#pragma once

namespace Engine
{

    enum class GamepadButtons
    {
        None,
        South,
        East,
        West,
        North,
        Back,
        Guide,
        Start,
        LeftStick,
        RightStick,
        LeftShoulder,
        RightShoulder,
        DpadUp,
        DpadDown,
        DpadLeft,
        DpadRight,
        Misc1,
        Paddle1,
        Paddle2,
        Paddle3,
        Paddle4,
        Touchpad,
        Misc2,
        Misc3,
        Misc4,
        Misc5,
        Misc6,
    };

    const char* GamepadButtonsToString(GamepadButtons button);

    bool GamepadButtonsFromString(const char* name, GamepadButtons& outButton);

}

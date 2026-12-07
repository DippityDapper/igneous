#pragma once

namespace Engine
{

    enum class MouseButtons
    {
        None,
        Left,
        Right,
        Middle,
        X1,
        X2,
        WheelUp,
        WheelDown,
        WheelLeft,
        WheelRight,
    };

    const char* MouseButtonsToString(MouseButtons button);

    bool MouseButtonsFromString(const char* name, MouseButtons& outButton);

}

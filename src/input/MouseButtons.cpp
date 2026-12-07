#include "igneous/input/MouseButtons.hpp"

#include <cstring>

namespace Engine
{
    namespace
    {
        struct MouseButtonName
        {
            const char* name;
            MouseButtons button;
        };

        constexpr MouseButtonName kMouseButtonNames[] = {
            {"none", MouseButtons::None},
            {"left", MouseButtons::Left},
            {"right", MouseButtons::Right},
            {"middle", MouseButtons::Middle},
            {"x1", MouseButtons::X1},
            {"x2", MouseButtons::X2},
            {"wheel_up", MouseButtons::WheelUp},
            {"wheel_down", MouseButtons::WheelDown},
            {"wheel_left", MouseButtons::WheelLeft},
            {"wheel_right", MouseButtons::WheelRight},
        };
    }

    const char* MouseButtonsToString(MouseButtons button)
    {
        for (const MouseButtonName& entry: kMouseButtonNames)
        {
            if (entry.button == button)
                return entry.name;
        }
        return "none";
    }

    bool MouseButtonsFromString(const char* name, MouseButtons& outButton)
    {
        if (!name)
            return false;

        for (const MouseButtonName& entry: kMouseButtonNames)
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

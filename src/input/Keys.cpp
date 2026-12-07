#include "igneous/input/Keys.hpp"

#include <cstring>

namespace Engine
{
    namespace
    {
        struct KeyName
        {
            const char* name;
            Keys key;
        };

        constexpr KeyName kKeyNames[] = {
            {"none", Keys::None},
            {"a", Keys::A},
            {"b", Keys::B},
            {"c", Keys::C},
            {"d", Keys::D},
            {"e", Keys::E},
            {"f", Keys::F},
            {"g", Keys::G},
            {"h", Keys::H},
            {"i", Keys::I},
            {"j", Keys::J},
            {"k", Keys::K},
            {"l", Keys::L},
            {"m", Keys::M},
            {"n", Keys::N},
            {"o", Keys::O},
            {"p", Keys::P},
            {"q", Keys::Q},
            {"r", Keys::R},
            {"s", Keys::S},
            {"t", Keys::T},
            {"u", Keys::U},
            {"v", Keys::V},
            {"w", Keys::W},
            {"x", Keys::X},
            {"y", Keys::Y},
            {"z", Keys::Z},
            {"0", Keys::Num0},
            {"1", Keys::Num1},
            {"2", Keys::Num2},
            {"3", Keys::Num3},
            {"4", Keys::Num4},
            {"5", Keys::Num5},
            {"6", Keys::Num6},
            {"7", Keys::Num7},
            {"8", Keys::Num8},
            {"9", Keys::Num9},
            {"f1", Keys::F1},
            {"f2", Keys::F2},
            {"f3", Keys::F3},
            {"f4", Keys::F4},
            {"f5", Keys::F5},
            {"f6", Keys::F6},
            {"f7", Keys::F7},
            {"f8", Keys::F8},
            {"f9", Keys::F9},
            {"f10", Keys::F10},
            {"f11", Keys::F11},
            {"f12", Keys::F12},
            {"f13", Keys::F13},
            {"f14", Keys::F14},
            {"f15", Keys::F15},
            {"f16", Keys::F16},
            {"f17", Keys::F17},
            {"f18", Keys::F18},
            {"f19", Keys::F19},
            {"f20", Keys::F20},
            {"f21", Keys::F21},
            {"f22", Keys::F22},
            {"f23", Keys::F23},
            {"f24", Keys::F24},
            {"space", Keys::Space},
            {"enter", Keys::Enter},
            {"escape", Keys::Escape},
            {"tab", Keys::Tab},
            {"backspace", Keys::Backspace},
            {"delete", Keys::Delete},
            {"insert", Keys::Insert},
            {"home", Keys::Home},
            {"end", Keys::End},
            {"page_up", Keys::PageUp},
            {"page_down", Keys::PageDown},
            {"left", Keys::Left},
            {"right", Keys::Right},
            {"up", Keys::Up},
            {"down", Keys::Down},
            {"l_shift", Keys::LShift},
            {"r_shift", Keys::RShift},
            {"l_ctrl", Keys::LCtrl},
            {"r_ctrl", Keys::RCtrl},
            {"l_alt", Keys::LAlt},
            {"r_alt", Keys::RAlt},
            {"l_gui", Keys::LGui},
            {"r_gui", Keys::RGui},
            {"caps_lock", Keys::CapsLock},
            {"num_lock", Keys::NumLock},
            {"scroll_lock", Keys::ScrollLock},
            {"print_screen", Keys::PrintScreen},
            {"pause", Keys::Pause},
            {"menu", Keys::Menu},
            {"grave", Keys::Grave},
            {"minus", Keys::Minus},
            {"equals", Keys::Equals},
            {"left_bracket", Keys::LeftBracket},
            {"right_bracket", Keys::RightBracket},
            {"backslash", Keys::Backslash},
            {"semicolon", Keys::Semicolon},
            {"apostrophe", Keys::Apostrophe},
            {"comma", Keys::Comma},
            {"period", Keys::Period},
            {"slash", Keys::Slash},
            {"kp_0", Keys::Kp0},
            {"kp_1", Keys::Kp1},
            {"kp_2", Keys::Kp2},
            {"kp_3", Keys::Kp3},
            {"kp_4", Keys::Kp4},
            {"kp_5", Keys::Kp5},
            {"kp_6", Keys::Kp6},
            {"kp_7", Keys::Kp7},
            {"kp_8", Keys::Kp8},
            {"kp_9", Keys::Kp9},
            {"kp_divide", Keys::KpDivide},
            {"kp_multiply", Keys::KpMultiply},
            {"kp_minus", Keys::KpMinus},
            {"kp_plus", Keys::KpPlus},
            {"kp_enter", Keys::KpEnter},
            {"kp_period", Keys::KpPeriod},
            {"unknown", Keys::Unknown},
        };
    }

    const char* KeysToString(Keys key)
    {
        for (const KeyName& entry: kKeyNames)
        {
            if (entry.key == key)
                return entry.name;
        }
        return "none";
    }

    bool KeysFromString(const char* name, Keys& outKey)
    {
        if (!name)
            return false;

        for (const KeyName& entry: kKeyNames)
        {
            if (std::strcmp(name, entry.name) == 0)
            {
                outKey = entry.key;
                return true;
            }
        }
        return false;
    }
}

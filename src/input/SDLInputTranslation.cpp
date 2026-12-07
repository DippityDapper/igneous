#include "igneous/input/SDLInputTranslation.hpp"

#include <algorithm>

namespace Engine::SDLInputTranslation
{
    namespace
    {
        struct KeyMapping
        {
            SDL_Keycode sdl;
            Keys key;
        };

        constexpr KeyMapping kKeyMappings[] = {
            {SDLK_A, Keys::A}, {SDLK_B, Keys::B}, {SDLK_C, Keys::C}, {SDLK_D, Keys::D},
            {SDLK_E, Keys::E}, {SDLK_F, Keys::F}, {SDLK_G, Keys::G}, {SDLK_H, Keys::H},
            {SDLK_I, Keys::I}, {SDLK_J, Keys::J}, {SDLK_K, Keys::K}, {SDLK_L, Keys::L},
            {SDLK_M, Keys::M}, {SDLK_N, Keys::N}, {SDLK_O, Keys::O}, {SDLK_P, Keys::P},
            {SDLK_Q, Keys::Q}, {SDLK_R, Keys::R}, {SDLK_S, Keys::S}, {SDLK_T, Keys::T},
            {SDLK_U, Keys::U}, {SDLK_V, Keys::V}, {SDLK_W, Keys::W}, {SDLK_X, Keys::X},
            {SDLK_Y, Keys::Y}, {SDLK_Z, Keys::Z},
            {SDLK_0, Keys::Num0}, {SDLK_1, Keys::Num1}, {SDLK_2, Keys::Num2}, {SDLK_3, Keys::Num3},
            {SDLK_4, Keys::Num4}, {SDLK_5, Keys::Num5}, {SDLK_6, Keys::Num6}, {SDLK_7, Keys::Num7},
            {SDLK_8, Keys::Num8}, {SDLK_9, Keys::Num9},
            {SDLK_F1, Keys::F1}, {SDLK_F2, Keys::F2}, {SDLK_F3, Keys::F3}, {SDLK_F4, Keys::F4},
            {SDLK_F5, Keys::F5}, {SDLK_F6, Keys::F6}, {SDLK_F7, Keys::F7}, {SDLK_F8, Keys::F8},
            {SDLK_F9, Keys::F9}, {SDLK_F10, Keys::F10}, {SDLK_F11, Keys::F11}, {SDLK_F12, Keys::F12},
            {SDLK_F13, Keys::F13}, {SDLK_F14, Keys::F14}, {SDLK_F15, Keys::F15}, {SDLK_F16, Keys::F16},
            {SDLK_F17, Keys::F17}, {SDLK_F18, Keys::F18}, {SDLK_F19, Keys::F19}, {SDLK_F20, Keys::F20},
            {SDLK_F21, Keys::F21}, {SDLK_F22, Keys::F22}, {SDLK_F23, Keys::F23}, {SDLK_F24, Keys::F24},
            {SDLK_SPACE, Keys::Space}, {SDLK_RETURN, Keys::Enter}, {SDLK_ESCAPE, Keys::Escape},
            {SDLK_TAB, Keys::Tab}, {SDLK_BACKSPACE, Keys::Backspace}, {SDLK_DELETE, Keys::Delete},
            {SDLK_INSERT, Keys::Insert}, {SDLK_HOME, Keys::Home}, {SDLK_END, Keys::End},
            {SDLK_PAGEUP, Keys::PageUp}, {SDLK_PAGEDOWN, Keys::PageDown},
            {SDLK_LEFT, Keys::Left}, {SDLK_RIGHT, Keys::Right}, {SDLK_UP, Keys::Up}, {SDLK_DOWN, Keys::Down},
            {SDLK_LSHIFT, Keys::LShift}, {SDLK_RSHIFT, Keys::RShift},
            {SDLK_LCTRL, Keys::LCtrl}, {SDLK_RCTRL, Keys::RCtrl},
            {SDLK_LALT, Keys::LAlt}, {SDLK_RALT, Keys::RAlt},
            {SDLK_LGUI, Keys::LGui}, {SDLK_RGUI, Keys::RGui},
            {SDLK_CAPSLOCK, Keys::CapsLock}, {SDLK_NUMLOCKCLEAR, Keys::NumLock}, {SDLK_SCROLLLOCK, Keys::ScrollLock},
            {SDLK_PRINTSCREEN, Keys::PrintScreen}, {SDLK_PAUSE, Keys::Pause}, {SDLK_MENU, Keys::Menu},
            {SDLK_GRAVE, Keys::Grave}, {SDLK_MINUS, Keys::Minus}, {SDLK_EQUALS, Keys::Equals},
            {SDLK_LEFTBRACKET, Keys::LeftBracket}, {SDLK_RIGHTBRACKET, Keys::RightBracket},
            {SDLK_BACKSLASH, Keys::Backslash}, {SDLK_SEMICOLON, Keys::Semicolon}, {SDLK_APOSTROPHE, Keys::Apostrophe},
            {SDLK_COMMA, Keys::Comma}, {SDLK_PERIOD, Keys::Period}, {SDLK_SLASH, Keys::Slash},
            {SDLK_KP_0, Keys::Kp0}, {SDLK_KP_1, Keys::Kp1}, {SDLK_KP_2, Keys::Kp2}, {SDLK_KP_3, Keys::Kp3},
            {SDLK_KP_4, Keys::Kp4}, {SDLK_KP_5, Keys::Kp5}, {SDLK_KP_6, Keys::Kp6}, {SDLK_KP_7, Keys::Kp7},
            {SDLK_KP_8, Keys::Kp8}, {SDLK_KP_9, Keys::Kp9},
            {SDLK_KP_DIVIDE, Keys::KpDivide}, {SDLK_KP_MULTIPLY, Keys::KpMultiply},
            {SDLK_KP_MINUS, Keys::KpMinus}, {SDLK_KP_PLUS, Keys::KpPlus},
            {SDLK_KP_ENTER, Keys::KpEnter}, {SDLK_KP_PERIOD, Keys::KpPeriod},
        };

        struct GamepadButtonMapping
        {
            SDL_GamepadButton sdl;
            GamepadButtons button;
        };

        constexpr GamepadButtonMapping kGamepadButtonMappings[] = {
            {SDL_GAMEPAD_BUTTON_SOUTH, GamepadButtons::South},
            {SDL_GAMEPAD_BUTTON_EAST, GamepadButtons::East},
            {SDL_GAMEPAD_BUTTON_WEST, GamepadButtons::West},
            {SDL_GAMEPAD_BUTTON_NORTH, GamepadButtons::North},
            {SDL_GAMEPAD_BUTTON_BACK, GamepadButtons::Back},
            {SDL_GAMEPAD_BUTTON_GUIDE, GamepadButtons::Guide},
            {SDL_GAMEPAD_BUTTON_START, GamepadButtons::Start},
            {SDL_GAMEPAD_BUTTON_LEFT_STICK, GamepadButtons::LeftStick},
            {SDL_GAMEPAD_BUTTON_RIGHT_STICK, GamepadButtons::RightStick},
            {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, GamepadButtons::LeftShoulder},
            {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, GamepadButtons::RightShoulder},
            {SDL_GAMEPAD_BUTTON_DPAD_UP, GamepadButtons::DpadUp},
            {SDL_GAMEPAD_BUTTON_DPAD_DOWN, GamepadButtons::DpadDown},
            {SDL_GAMEPAD_BUTTON_DPAD_LEFT, GamepadButtons::DpadLeft},
            {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, GamepadButtons::DpadRight},
            {SDL_GAMEPAD_BUTTON_MISC1, GamepadButtons::Misc1},
            {SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1, GamepadButtons::Paddle1},
            {SDL_GAMEPAD_BUTTON_LEFT_PADDLE1, GamepadButtons::Paddle2},
            {SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2, GamepadButtons::Paddle3},
            {SDL_GAMEPAD_BUTTON_LEFT_PADDLE2, GamepadButtons::Paddle4},
            {SDL_GAMEPAD_BUTTON_TOUCHPAD, GamepadButtons::Touchpad},
            {SDL_GAMEPAD_BUTTON_MISC2, GamepadButtons::Misc2},
            {SDL_GAMEPAD_BUTTON_MISC3, GamepadButtons::Misc3},
            {SDL_GAMEPAD_BUTTON_MISC4, GamepadButtons::Misc4},
            {SDL_GAMEPAD_BUTTON_MISC5, GamepadButtons::Misc5},
            {SDL_GAMEPAD_BUTTON_MISC6, GamepadButtons::Misc6},
        };
    }

    Keys ToKeys(SDL_Keycode key)
    {
        for (const KeyMapping& mapping: kKeyMappings)
        {
            if (mapping.sdl == key)
                return mapping.key;
        }
        return Keys::Unknown;
    }

    SDL_Keycode FromKeys(Keys key)
    {
        for (const KeyMapping& mapping: kKeyMappings)
        {
            if (mapping.key == key)
                return mapping.sdl;
        }
        return SDLK_UNKNOWN;
    }

    MouseButtons ToMouseButtons(Uint8 sdlButton)
    {
        switch (sdlButton)
        {
            case SDL_BUTTON_LEFT:
                return MouseButtons::Left;
            case SDL_BUTTON_RIGHT:
                return MouseButtons::Right;
            case SDL_BUTTON_MIDDLE:
                return MouseButtons::Middle;
            case SDL_BUTTON_X1:
                return MouseButtons::X1;
            case SDL_BUTTON_X2:
                return MouseButtons::X2;
            default:
                return MouseButtons::None;
        }
    }

    SDL_MouseButtonFlags FromMouseButtons(MouseButtons button)
    {
        switch (button)
        {
            case MouseButtons::Left:
                return SDL_BUTTON_LEFT;
            case MouseButtons::Right:
                return SDL_BUTTON_RIGHT;
            case MouseButtons::Middle:
                return SDL_BUTTON_MIDDLE;
            case MouseButtons::X1:
                return SDL_BUTTON_X1;
            case MouseButtons::X2:
                return SDL_BUTTON_X2;
            default:
                return 0;
        }
    }

    GamepadButtons ToGamepadButtons(SDL_GamepadButton button)
    {
        for (const GamepadButtonMapping& mapping: kGamepadButtonMappings)
        {
            if (mapping.sdl == button)
                return mapping.button;
        }
        return GamepadButtons::None;
    }

    SDL_GamepadButton FromGamepadButtons(GamepadButtons button)
    {
        for (const GamepadButtonMapping& mapping: kGamepadButtonMappings)
        {
            if (mapping.button == button)
                return mapping.sdl;
        }
        return SDL_GAMEPAD_BUTTON_INVALID;
    }

    void ToGamepadAxis(SDL_GamepadAxis axis, float rawValue, GamepadAxis& outActiveAxis, float& outActiveValue, GamepadAxis& outOppositeAxis)
    {
        auto clampHalf = [](float value, bool positive)
        {
            return positive ? std::clamp(value, 0.0f, 1.0f) : std::clamp(-value, 0.0f, 1.0f);
        };

        switch (axis)
        {
            case SDL_GAMEPAD_AXIS_LEFTX:
                outActiveAxis = rawValue >= 0.0f ? GamepadAxis::LeftXRight : GamepadAxis::LeftXLeft;
                outOppositeAxis = rawValue >= 0.0f ? GamepadAxis::LeftXLeft : GamepadAxis::LeftXRight;
                outActiveValue = clampHalf(rawValue, rawValue >= 0.0f);
                return;
            case SDL_GAMEPAD_AXIS_LEFTY:
                outActiveAxis = rawValue >= 0.0f ? GamepadAxis::LeftYDown : GamepadAxis::LeftYUp;
                outOppositeAxis = rawValue >= 0.0f ? GamepadAxis::LeftYUp : GamepadAxis::LeftYDown;
                outActiveValue = clampHalf(rawValue, rawValue >= 0.0f);
                return;
            case SDL_GAMEPAD_AXIS_RIGHTX:
                outActiveAxis = rawValue >= 0.0f ? GamepadAxis::RightXRight : GamepadAxis::RightXLeft;
                outOppositeAxis = rawValue >= 0.0f ? GamepadAxis::RightXLeft : GamepadAxis::RightXRight;
                outActiveValue = clampHalf(rawValue, rawValue >= 0.0f);
                return;
            case SDL_GAMEPAD_AXIS_RIGHTY:
                outActiveAxis = rawValue >= 0.0f ? GamepadAxis::RightYDown : GamepadAxis::RightYUp;
                outOppositeAxis = rawValue >= 0.0f ? GamepadAxis::RightYUp : GamepadAxis::RightYDown;
                outActiveValue = clampHalf(rawValue, rawValue >= 0.0f);
                return;
            case SDL_GAMEPAD_AXIS_LEFT_TRIGGER:
                outActiveAxis = GamepadAxis::TriggerLeft;
                outOppositeAxis = GamepadAxis::None;
                outActiveValue = std::clamp(rawValue, 0.0f, 1.0f);
                return;
            case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER:
                outActiveAxis = GamepadAxis::TriggerRight;
                outOppositeAxis = GamepadAxis::None;
                outActiveValue = std::clamp(rawValue, 0.0f, 1.0f);
                return;
            default:
                outActiveAxis = GamepadAxis::None;
                outOppositeAxis = GamepadAxis::None;
                outActiveValue = 0.0f;
                return;
        }
    }
}

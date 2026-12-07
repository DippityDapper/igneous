#pragma once

#include "igneous/input/GamepadAxis.hpp"
#include "igneous/input/GamepadButtons.hpp"
#include "igneous/input/Keys.hpp"
#include "igneous/input/MouseButtons.hpp"

#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_mouse.h>

namespace Engine::SDLInputTranslation
{
    Keys ToKeys(SDL_Keycode key);

    SDL_Keycode FromKeys(Keys key);

    MouseButtons ToMouseButtons(Uint8 sdlButton);

    SDL_MouseButtonFlags FromMouseButtons(MouseButtons button);

    GamepadButtons ToGamepadButtons(SDL_GamepadButton button);

    SDL_GamepadButton FromGamepadButtons(GamepadButtons button);

    /// Splits one physical SDL gamepad axis into up to two semantic (directional) igneous
    /// axes, since a single stick axis is bindable as two independent pseudo-buttons.
    /// `outActiveAxis` receives the axis matching the sign of `rawValue` (clamped 0..1);
    /// `outOppositeAxis` is the other direction, which the caller should zero out.
    void ToGamepadAxis(SDL_GamepadAxis axis, float rawValue, GamepadAxis& outActiveAxis, float& outActiveValue, GamepadAxis& outOppositeAxis);
}

#pragma once

#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "igneous/engine/Vec2.hpp"
#include "igneous/input/GamepadAxis.hpp"
#include "igneous/input/GamepadButtons.hpp"
#include "igneous/input/InputEvent.hpp"
#include "igneous/input/InputLayer.hpp"
#include "igneous/input/Keys.hpp"
#include "igneous/input/MouseButtons.hpp"
#include "SDL3/SDL_events.h"

namespace Engine
{

    class InputMap;
    class InputAction;

    class Input
    {
      public:

        static constexpr const char* GameplayLayer = "gameplay";
        static constexpr const char* UILayer = "ui";
        static constexpr const char* MenuLayer = "menu";

      private:

        struct SemanticAxisState
        {
            float value = 0.0f;
            bool handled = false;
        };

        static inline std::map<std::string, std::unique_ptr<InputLayer>> layers{};

        static inline std::unordered_map<Keys, InputEvent> keyEvents{};

        static inline std::unordered_map<MouseButtons, InputEvent> mouseEvents{};

        static inline std::unordered_map<SDL_JoystickID, SDL_Gamepad*> gamepads{};

        static inline std::unordered_map<SDL_JoystickID, std::unordered_map<GamepadButtons, InputEvent>> gamepadButtonEvents{};

        static inline std::unordered_map<SDL_JoystickID, std::unordered_map<GamepadAxis, SemanticAxisState>> gamepadSemanticAxisStates{};

        static inline std::shared_ptr<InputMap> inputMap{};

        static inline float mouseX = 0;

        static inline float mouseY = 0;

        static inline float mouseVelX = 0;

        static inline float mouseVelY = 0;

        static inline float mouseWheelVelX = 0;

        static inline float mouseWheelVelY = 0;

        static void UpdateSemanticGamepadAxis(SDL_JoystickID instanceId, SDL_GamepadAxis axis, float value);

      public:

        static bool Init();

        static bool InitGamepads();

        static void ResetEvents();

        static void HandleEvent(SDL_Event& event);

        static bool AddInputLayer(const std::string& layerName, int priority);

        static bool RemoveInputLayer(const std::string& layerName);

        static std::vector<InputLayer*> GetInputLayers();

        static void SetInputMap(std::shared_ptr<InputMap> map);

        static InputMap* GetInputMap();

        static InputAction* GetInputAction(const std::string& actionName);

        static float GetAction(const std::string& actionName);

        static bool IsActionPressed(const std::string& actionName);

        static bool IsActionJustPressed(const std::string& actionName);

        static bool IsActionJustReleased(const std::string& actionName);

        static float GetAxis(const std::string& positiveAction, const std::string& negativeAction);

        static void HandleKey(Keys key);

        static void HandleButton(MouseButtons mouseButton);

        static void HandleAllKeys(const std::vector<Keys>* exceptions = nullptr);

        static void HandleAllButtons(const std::vector<MouseButtons>* exceptions = nullptr);

        static void HandleAllGamepadButtons(const std::vector<GamepadButtons>* exceptions = nullptr);

        static void HandleAllGamepadAxes(const std::vector<GamepadAxis>* exceptions = nullptr);

        static void HandleAllInputs(
            const std::vector<Keys>* keyExceptions = nullptr,
            const std::vector<MouseButtons>* mouseButtonExceptions = nullptr,
            const std::vector<GamepadButtons>* gamepadButtonExceptions = nullptr,
            const std::vector<GamepadAxis>* gamepadAxisExceptions = nullptr);

        static bool IsKeyHandled(Keys key);

        static bool IsButtonHandled(MouseButtons mouseButton);

        static bool IsKeyDown(Keys key, bool skipIfHandled = true);

        static bool IsKeyJustPressed(Keys key, bool skipIfHandled = true);

        static bool IsKeyJustReleased(Keys key);

        static bool IsMouseButtonDown(MouseButtons mouseButton, bool skipIfHandled = true);

        static bool IsButtonJustPressed(MouseButtons mouseButton, bool skipIfHandled = true);

        static bool IsButtonJustReleased(MouseButtons mouseButton);

        static bool IsWindowResized();

        static Vec2<float> GetMouseScreenPosition();

        static Vec2<float> GetMouseVelocity();

        static Vec2<float> GetMouseWheelVelocity();

        static bool IsGamepadButtonDown(SDL_JoystickID instanceId, GamepadButtons button, bool skipIfHandled = true);

        static bool IsGamepadButtonJustPressed(SDL_JoystickID instanceId, GamepadButtons button, bool skipIfHandled = true);

        static bool IsGamepadButtonJustReleased(SDL_JoystickID instanceId, GamepadButtons button);

        static float GetGamepadAxis(SDL_JoystickID instanceId, GamepadAxis axis, float deadZone = 0.3f, bool skipIfHandled = true);

        static void HandleGamepadAxis(SDL_JoystickID instanceId, GamepadAxis axis);

        static bool IsGamepadAxisHandled(SDL_JoystickID instanceId, GamepadAxis axis);

        static std::vector<SDL_JoystickID> GetConnectedGamepads();

        static void HandleGamepadButton(SDL_JoystickID instanceId, GamepadButtons button);

        static bool IsGamepadButtonHandled(SDL_JoystickID instanceId, GamepadButtons button);

        static Vec2<float> GetGamepadStick(
            SDL_JoystickID instanceId,
            GamepadAxis xAxis,
            GamepadAxis yAxis,
            float deadZone = 0.3f,
            bool skipIfHandled = true);

        static void RumbleGamepad(SDL_JoystickID instanceId, float lowFrequency, float highFrequency, uint32_t durationMs);

        static void RumbleGamepadTriggers(SDL_JoystickID instanceId, float leftRumble, float rightRumble, uint32_t durationMs);
    };
}

#pragma once

#include "igneous/input/GamepadAxis.hpp"
#include "igneous/input/GamepadButtons.hpp"
#include "igneous/input/Keys.hpp"
#include "igneous/input/MouseButtons.hpp"

#include <memory>

namespace Engine
{

    enum class InputBindingType
    {
        Key,
        Mouse,
        GamepadButton,
        GamepadAxis,
    };

    class InputBinding
    {
      public:

        virtual ~InputBinding() = default;

        virtual InputBindingType GetType() const = 0;

        virtual float GetValue() const = 0;

        virtual bool IsJustPressed() const = 0;

        virtual bool IsJustReleased() const = 0;
    };

    class KeyBinding final : public InputBinding
    {
      public:

        explicit KeyBinding(Keys key);

        InputBindingType GetType() const override;

        float GetValue() const override;

        bool IsJustPressed() const override;

        bool IsJustReleased() const override;

        Keys GetKey() const;

      private:

        Keys key{};
    };

    class MouseButtonBinding final : public InputBinding
    {
      public:

        explicit MouseButtonBinding(MouseButtons button);

        InputBindingType GetType() const override;

        float GetValue() const override;

        bool IsJustPressed() const override;

        bool IsJustReleased() const override;

        MouseButtons GetButton() const;

      private:

        MouseButtons button{};
    };

    class GamepadButtonBinding final : public InputBinding
    {
      public:

        explicit GamepadButtonBinding(GamepadButtons button);

        InputBindingType GetType() const override;

        float GetValue() const override;

        bool IsJustPressed() const override;

        bool IsJustReleased() const override;

        GamepadButtons GetButton() const;

      private:

        GamepadButtons button{};
    };

    class GamepadAxisBinding final : public InputBinding
    {
      public:

        explicit GamepadAxisBinding(GamepadAxis axis);

        InputBindingType GetType() const override;

        float GetValue() const override;

        bool IsJustPressed() const override;

        bool IsJustReleased() const override;

        GamepadAxis GetAxis() const;

      private:

        GamepadAxis axis{};
    };

    std::unique_ptr<InputBinding> MakeKeyBinding(Keys key);

    std::unique_ptr<InputBinding> MakeMouseButtonBinding(MouseButtons button);

    std::unique_ptr<InputBinding> MakeGamepadButtonBinding(GamepadButtons button);

    std::unique_ptr<InputBinding> MakeGamepadAxisBinding(GamepadAxis axis);

}

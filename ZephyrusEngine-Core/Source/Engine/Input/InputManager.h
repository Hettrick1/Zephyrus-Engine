#pragma once
#include "InputAction.h"
#include "InputActionBool.h"
#include "InputActionAxis1D.h"
#include "InputActionAxis2D.h"
#include "GLFW/glfw3.h"
#include <unordered_map>

class ISceneContext;

namespace Zephyrus::Inputs 
{
    /// Represents the manager of the input bindings and events.
    class InputManager
    {
    private:
        GLFWwindow* mWindow{ nullptr };

        std::unordered_map<std::string, std::unique_ptr<InputAction>> mActions;

        Vector2D mMousePos;
        Vector2D mMouseDelta;
        Vector2D mLastCenter;

        bool mIsMouseRelative{ false };

        bool mMouseWasActive{ false };
    public:
        InputManager() = delete;
        /// Constructs an input manager.
        InputManager(GLFWwindow* pWindow);
        /// Destructs the input manager.
        ~InputManager();

        /// Resets the axis values.
        void NewFrame();
        /// Polls the keyboard and mouse for trigger events.
        void UpdateKeysAndButtons();
        /// Polls the gamepad.
        void UpdateGamepad();

        /// Shows or hides the cursor.
        void SetCursorVisible(bool pIsVible) const
        {
            if (pIsVible)
                glfwSetInputMode(mWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            else
                glfwSetInputMode(mWindow, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
        }

        /// Enables or disables the relative cursor mode.
        void SetCursorRelative(bool pIsRelative)
        {
            if (pIsRelative)
            {
                glfwSetInputMode(mWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                double x, y;
                glfwGetCursorPos(mWindow, &x, &y);
                mMousePos.x = static_cast<float>(x);
                mMousePos.y = static_cast<float>(y);
                mIsMouseRelative = true;
            }
            else
            {
                glfwSetInputMode(mWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
                mIsMouseRelative = false;
            }
        }

        /// Creates a boolean action.
        InputActionBool& CreateBool(const std::string& pName);
        /// Creates a 1D axis action.
        InputActionAxis1D& CreateAxis1D(const std::string& pName);
        /// Creates a 2D axis action.
        InputActionAxis2D& CreateAxis2D(const std::string& pName);

        /// Returns the action that matches a name.
        InputAction* GetAction(const std::string& pName);

        /// Handles the mouse movement.
        void OnMouseMove();
        /// Handles the mouse scroll.
        void OnScroll(double pXOffset, double pYOffset);

        /// Gives the input priority to this manager.
        void SetPriority();
        /// Checks whether this manager has the input priority.
        bool HasPriority() const
        {
            if (glfwGetWindowUserPointer(mWindow) == this)
            {
                return true;
            }
            return false;
        }
    };
}
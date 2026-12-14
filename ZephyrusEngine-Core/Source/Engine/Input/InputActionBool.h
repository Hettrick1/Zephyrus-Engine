#pragma once
#include "InputAction.h"

namespace Zephyrus::Inputs 
{
    /// Represents an input action that is either pressed or not pressed.
    class InputActionBool : public InputAction
    {
    private:
        std::vector<int> mKeys;
        std::vector<int> mMouseButtons;

    public:
        std::function<void()> mOnTriggered;

    public:
        /// Constructs a boolean action.
        InputActionBool(const std::string& pName)
            : InputAction(pName, ActionType::Boolean) {
        }

        /// Binds a key to the action.
        void BindKey(int pKey) { mKeys.push_back(pKey); }
        bool IsBoundToKey(int pKey) const override
        {
            for (int k : mKeys)
                if (k == pKey)
                {
                    return true;
                }
            return false;
        }

        /// Binds a mouse button to the action.
        void BindMouseButton(int pButton) { mMouseButtons.push_back(pButton); }
        bool IsBoundToMouse(int pButton) const override
        {
            for (int k : mMouseButtons)
                if (k == pButton)
                {
                    return true;
                }
            return false;
        }

        /// Calls the started callback.
        void TriggerStarted() const { if (mOnStarted) mOnStarted(); }
        /// Calls the triggered callback.
        void TriggerTriggered() const { if (mOnTriggered) mOnTriggered(); }
        /// Calls the released callback.
        void TriggerReleased() const { if (mOnReleased) mOnReleased(); }

        /// Returns a copy of the bound keys.
        std::vector<int> GetKeys() const { return mKeys; }
        /// Returns a copy of the bound mouse buttons.
        std::vector<int> GetMouseButtons() const { return mMouseButtons; }
    };

}

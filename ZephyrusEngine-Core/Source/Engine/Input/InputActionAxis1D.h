#pragma once
#include "InputAction.h"

namespace Zephyrus::Inputs 
{
    /// Represents an input action with a one-dimensional value.
    class InputActionAxis1D : public InputAction 
    {
    public:
        /// The value of each bound key.
        std::unordered_map<int, float> mKeyValues;
        /// The value of each bound mouse button.
        std::unordered_map<int, float> mMouseValues;
        float mValue = 0.f;
        std::function<void(float)> mOnTriggered;

    public:
        /// Constructs a 1D axis action.
        InputActionAxis1D(const std::string& pName)
            : InputAction(pName, ActionType::Axis1D) 
        {}

        /// Binds a key to a value.
        void BindKeyValue(int pKey, float pValue)
        {
            mKeyValues[pKey] = pValue;
        }

        /// Binds a mouse button to a value.
        void BindMouseValue(int pKey, float pValue)
        {
            mMouseValues[pKey] = pValue;
        }

        bool IsBoundToKey(int pKey) const override
        {
            if (mKeyValues.contains(pKey))
            {
                return true;
            }
            return false;
        }

        bool IsBoundToMouse(int pButton) const override
        {
            if (mMouseValues.contains(pButton))
            {
                return true;
            }
            return false;
        }

        /// Calls the started callback.
        void TriggerStarted() const { if (mOnStarted) mOnStarted(); }
        /// Updates the value and calls the triggered callback.
        void TriggerTriggered(float pDelta)
        {
            mValue = pDelta;
            if (mOnTriggered) mOnTriggered(mValue);
        }
        /// Calls the released callback.
        void TriggerReleased() const { if (mOnReleased) mOnReleased(); }

        /// Resets the value to zero.
        void Reset() { mValue = 0; }

        /// Returns a copy of the key values.
        std::unordered_map<int, float> GetKeyValues() const { return mKeyValues; }
        /// Returns a copy of the mouse button values.
        std::unordered_map<int, float> GetMouseValues() const { return mMouseValues; }
    };
}
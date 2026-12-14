#pragma once
#include "InputAction.h"

#include <unordered_map>
#include "Vector2D.h"

namespace Zephyrus::Inputs 
{
    /// Represents an input action with a two-dimensional value.
    class InputActionAxis2D : public InputAction 
    {
    public:
        /// The value of each bound key.
        std::unordered_map<int, Vector2D> mKeyValues;
        /// The value of each bound mouse button.
        std::unordered_map<int, Vector2D> mMouseValues;
        Vector2D value = { 0,0 };
        std::function<void(Vector2D)> mOnTriggered;

    public:
        /// Constructs a 2D axis action.
        InputActionAxis2D(const std::string& pName)
            : InputAction(pName, ActionType::Axis2D) 
        {}

        /// Binds a key to a value.
        void BindKeyValue(int pKey, const Vector2D& pValue)
        {
            mKeyValues[pKey] = pValue;
        }
        /// Binds a mouse button to a value.
        void BindMouseValue(int pKey, const Vector2D& pValue)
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
        void TriggerTriggered(const Vector2D& v) {
            value = v;
            if (mOnTriggered) mOnTriggered(value);
        }
        /// Calls the released callback.
        void TriggerReleased() const { if (mOnReleased) mOnReleased(); }

        /// Resets the value to zero.
        void Reset() { value = { 0,0 }; }

        /// Returns a copy of the key values.
        std::unordered_map<int, Vector2D> GetKeyValues() const { return mKeyValues; }
        /// Returns a copy of the mouse button values.
        std::unordered_map<int, Vector2D> GetMouseValues() const { return mMouseValues; }
    };
}
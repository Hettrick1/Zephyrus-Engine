#pragma once

#include "PropertyFlags.h"
#include <string>
#include <functional>

namespace Zephyrus
{
    /// Represents the optional settings of a property.
    struct PropertyMetadata
    {
        uint16_t flags = 0;

        float minFValue = 0.0f;
        float maxFValue = 0.0f;

        int minIValue = 0;
        int maxIValue = 0;

        bool hasFRange = false;
        bool hasIRange = false;

        /// The result of the display condition.
        bool condition = false;

        std::string tooltip;
        std::string displayName;
        std::string category;

        /// The drop-down label for true.
        std::string trueValue;
        /// The drop-down label for false.
        std::string falseValue;

        std::function<void()> buttonCallback;
        std::string callbackName;
    };

    /// Merges two metadata, with priority to the values set in the second one.
    inline PropertyMetadata operator|(PropertyMetadata a, const PropertyMetadata& b) {

        a.flags |= b.flags;

        if (b.hasFRange)
        {
            a.minFValue = b.minFValue;
            a.maxFValue = b.maxFValue;
            a.hasFRange = true;
        }

        if (b.hasIRange)
        {
            a.minIValue = b.minIValue;
            a.maxIValue = b.maxIValue;
            a.hasIRange = true;
        }

        if (b.condition)
            a.condition = true;

        if (!b.tooltip.empty())
            a.tooltip = b.tooltip;

        if (!b.displayName.empty())
            a.displayName = b.displayName;

        if (!b.category.empty())
            a.category = b.category;

        if (!b.trueValue.empty())
            a.trueValue = b.trueValue;

        if (!b.falseValue.empty())
            a.falseValue = b.falseValue;

        if (b.buttonCallback)
            a.buttonCallback = b.buttonCallback;

        if (!b.callbackName.empty())
            a.callbackName = b.callbackName;

        return a;
    }

    /// Creates metadata for a float range.
    inline PropertyMetadata Range(float min, float max)
    {
        PropertyMetadata m;
        m.flags |= PropertyFlags::Range;
        m.minFValue = min;
        m.maxFValue = max;
        m.hasFRange = true;
        return m;
    }

    /// Creates metadata for an integer range.
    inline PropertyMetadata Range(int min, int max)
    {
        PropertyMetadata m;
        m.flags |= PropertyFlags::Range;
        m.minIValue = min;
        m.maxIValue = max;
        m.hasIRange = true;
        return m;
    }

    /// Creates metadata for a drop-down with two labels.
    inline PropertyMetadata DropDown(const std::string& trueLabel, const std::string& falseLabel)
    {
        PropertyMetadata m;
        m.flags |= PropertyFlags::DropDown;
        m.trueValue = trueLabel;
        m.falseValue = falseLabel;
        return m;
    }

    /// Creates metadata that disables editing in the editor.
    inline PropertyMetadata ReadOnly()
    {
        PropertyMetadata m;
        m.flags |= PropertyFlags::Disable_In_Editor;
        return m;
    }

    /// Creates metadata for a tooltip.
    inline PropertyMetadata Tooltip(const std::string& text)
    {
        PropertyMetadata m;
        m.flags |= PropertyFlags::Tooltip;
        m.tooltip = text;
        return m;
    }

    /// Creates metadata for a display name.
    inline PropertyMetadata DisplayName(const std::string& name)
    {
        PropertyMetadata m;
        m.flags |= PropertyFlags::DisplayName;
        m.displayName = name;
        return m;
    }

    /// Creates metadata for a category.
    inline PropertyMetadata Category(const std::string& cat)
    {
        PropertyMetadata m;
        m.flags |= PropertyFlags::Category;
        m.category = cat;
        return m;
    }

    /// Creates metadata for a conditional display behavior.
    inline PropertyMetadata Condition(const bool condition, PropertyFlags::Flags showBehavior = PropertyFlags::Disable_In_Editor)
    {
        PropertyMetadata m;
        m.flags |= PropertyFlags::Condition;
        m.flags |= showBehavior;
        m.condition = condition;
        return m;
    }

    /// Creates metadata for a callback.
    inline PropertyMetadata Callback(std::function<void()> callback, const std::string CallbackName = "")
    {
        PropertyMetadata m;
        m.flags |= PropertyFlags::Callback;
        m.buttonCallback = callback;
        m.callbackName = CallbackName;
        return m;
    }
}

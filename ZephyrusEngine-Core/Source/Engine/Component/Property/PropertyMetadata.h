#pragma once

#include "PropertyFlags.h"
#include <string>
#include <functional>

namespace Zephyrus
{
    /// Represents the optional settings of a property.
    struct PropertyMetadata
    {
        uint16_t PropertyFlags{ 0 };

        float MinFValue{ 0.0f };
        float MaxFValue{ 0.0f };

        int MinIValue{ 0 };
        int MaxIValue{ 0 };

        bool HasFRange{ false };
        bool HasIRange{ false };

        /// The result of the display condition.
        bool Condition{ false };

        std::string Tooltip;
        std::string DisplayName;
        std::string Category;

        /// The drop-down label for true.
        std::string TrueValue;
        /// The drop-down label for false.
        std::string FalseValue;

        std::function<void()> ButtonCallback;
        std::string CallbackName;
    };

    /// Merges two metadata, with priority to the values set in the second one.
    inline PropertyMetadata operator|(PropertyMetadata a, const PropertyMetadata& b) {

        a.PropertyFlags |= b.PropertyFlags;

        if (b.HasFRange)
        {
            a.MinFValue = b.MinFValue;
            a.MaxFValue = b.MaxFValue;
            a.HasFRange = true;
        }

        if (b.HasIRange)
        {
            a.MinIValue = b.MinIValue;
            a.MaxIValue = b.MaxIValue;
            a.HasIRange = true;
        }

        if (b.Condition)
            a.Condition = true;

        if (!b.Tooltip.empty())
            a.Tooltip = b.Tooltip;

        if (!b.DisplayName.empty())
            a.DisplayName = b.DisplayName;

        if (!b.Category.empty())
            a.Category = b.Category;

        if (!b.TrueValue.empty())
            a.TrueValue = b.TrueValue;

        if (!b.FalseValue.empty())
            a.FalseValue = b.FalseValue;

        if (b.ButtonCallback)
            a.ButtonCallback = b.ButtonCallback;

        if (!b.CallbackName.empty())
            a.CallbackName = b.CallbackName;

        return a;
    }

    /// Creates metadata for a float range.
    inline PropertyMetadata Range(float min, float max)
    {
        PropertyMetadata m;
        m.PropertyFlags |= PropertyFlags::Range;
        m.MinFValue = min;
        m.MaxFValue = max;
        m.HasFRange = true;
        return m;
    }

    /// Creates metadata for an integer range.
    inline PropertyMetadata Range(int min, int max)
    {
        PropertyMetadata m;
        m.PropertyFlags |= PropertyFlags::Range;
        m.MinIValue = min;
        m.MaxIValue = max;
        m.HasIRange = true;
        return m;
    }

    /// Creates metadata for a drop-down with two labels.
    inline PropertyMetadata DropDown(const std::string& trueLabel, const std::string& falseLabel)
    {
        PropertyMetadata m;
        m.PropertyFlags |= PropertyFlags::DropDown;
        m.TrueValue = trueLabel;
        m.FalseValue = falseLabel;
        return m;
    }

    /// Creates metadata that disables editing in the editor.
    inline PropertyMetadata ReadOnly()
    {
        PropertyMetadata m;
        m.PropertyFlags |= PropertyFlags::Disable_In_Editor;
        return m;
    }

    /// Creates metadata for a tooltip.
    inline PropertyMetadata Tooltip(const std::string& text)
    {
        PropertyMetadata m;
        m.PropertyFlags |= PropertyFlags::Tooltip;
        m.Tooltip = text;
        return m;
    }

    /// Creates metadata for a display name.
    inline PropertyMetadata DisplayName(const std::string& name)
    {
        PropertyMetadata m;
        m.PropertyFlags |= PropertyFlags::DisplayName;
        m.DisplayName = name;
        return m;
    }

    /// Creates metadata for a category.
    inline PropertyMetadata Category(const std::string& cat)
    {
        PropertyMetadata m;
        m.PropertyFlags |= PropertyFlags::Category;
        m.Category = cat;
        return m;
    }

    /// Creates metadata for a conditional display behavior.
    inline PropertyMetadata Condition(const bool condition, PropertyFlags::EditorPropertyFlags showBehavior = PropertyFlags::Disable_In_Editor)
    {
        PropertyMetadata m;
        m.PropertyFlags |= PropertyFlags::Condition;
        m.PropertyFlags |= showBehavior;
        m.Condition = condition;
        return m;
    }

    /// Creates metadata for a callback.
    inline PropertyMetadata Callback(std::function<void()> callback, const std::string CallbackName = "")
    {
        PropertyMetadata m;
        m.PropertyFlags |= PropertyFlags::Callback;
        m.ButtonCallback = callback;
        m.CallbackName = CallbackName;
        return m;
    }
}

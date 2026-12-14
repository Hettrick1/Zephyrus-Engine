#pragma once
#include "ActionType.h"
#include <functional>
#include "Vector2D.h"
#include <vector>

namespace Zephyrus::Inputs 
{
	/// Represents the base class of an input action.
	class InputAction
	{
	protected:
		std::string mName;
		ActionType mType;

	public:
		bool mIsDown = false;
		bool mIsMouseAxis = false;

		std::function<void()> mOnStarted;
		std::function<void()> mOnReleased;

	public:
		/// Constructs an input action.
		InputAction(const std::string& pName, ActionType pType);
		/// Destructs the input action.
		virtual ~InputAction() = default;

		/// Sets the name of the action.
		void SetName(const std::string& pName);

		/// Returns the name of the action.
		const std::string& GetName() const { return mName; }
		/// Returns the type of the action.
		ActionType GetType() const { return mType; }

		/// Checks whether the action is bound to a key.
		virtual bool IsBoundToKey(int pKey) const = 0;
		/// Checks whether the action is bound to a mouse button.
		virtual bool IsBoundToMouse(int pButton) const = 0;
	};

}
#pragma once
#include "Matrix4DRow.h"
#include "Vector3D.h"
#include "rapidjson/document.h"
#include <algorithm>
#include <string>
#include <vector>
#include <string_view>
#include "JSONUtils.h"
#include "Property/PropertyDescriptor.h"

namespace Zephyrus::ActorComponent
{
	class Actor;
	/// Represents the base class of the components of an actor.
	class Component
	{
	protected:
		bool mIsActive{ true };
		Actor* mOwner{ nullptr };
		int mUpdateOrder{ 0 };
		Matrix4DRow mRelativeTransform{ Matrix4DRow::Identity };
		Vector3D mRelativePosition;
		Vector3D mRelativeSize;
		Quaternion mRelativeRotation;
		std::vector<std::string> mComponentTags;
		std::string mType;
		std::string mComponentName;
		std::string mComponentId;
		Component* mParent{ nullptr };
		std::vector<Component*> mChildren;
	public:
		Component() = delete;
		/// Constructs a component.
		Component(Actor* pOwner, const std::string& pName = "", int pUpdateOrder = 0);
		/// Destructs the component.
		virtual ~Component();

		/// Sets the ID of the component.
		void SetId(const std::string& pId);
		/// Returns the ID of the component.
		inline std::string GetId() const { return mComponentId; }

		/// Starts the component.
		virtual void OnStart();
		/// Updates the component.
		virtual void Update();
		/// Ends the component.
		virtual void OnEnd();

		/// Returns the properties of the component.
		virtual std::vector<PropertyDescriptor> GetProperties();

		/// Deserializes the component.
		virtual void Deserialize(Serialization::IDeserializer& pReader);
		/// Begins the serialization of the component.
		virtual void BeginSerialize(Serialization::ISerializer& pWriter);
		/// Serializes the component.
		virtual void Serialize(Serialization::ISerializer& pWriter);
		/// Ends the serialization of the component.
		virtual void EndSerialize(Serialization::ISerializer& pWriter);

		/// Sets the relative position of the component.
		void SetRelativePosition(const Vector3D& pPosition);
		/// Sets the relative size of the component.
		void SetRelativeSize(const Vector3D& pSize);
		/// Sets the relative rotation of the component.
		void SetRelativeRotation(const Quaternion& pRotation);
		/// Rotates the component around its relative X axis, in degrees.
		void RelativeRotateX(float pAngle);
		/// Rotates the component around its relative Y axis, in degrees.
		void RelativeRotateY(float pAngle);
		/// Rotates the component around its relative Z axis, in degrees.
		void RelativeRotateZ(float pAngle);

		/// Enables or disables the component.
		virtual inline void SetActive(bool pActive) { mIsActive = pActive; }
		/// Checks whether the component is active.
		inline bool GetActive() const { return mIsActive; }

		/// Adds a tag to the component.
		void AddTag(std::string_view pTag);
		/// Removes a tag from the component.
		void RemoveTag(std::string_view pTag);
		/// Checks whether the component has a tag.
		inline bool HasTag(std::string_view pTag) const
		{
			return std::find(mComponentTags.begin(), mComponentTags.end(), pTag) != mComponentTags.end();
		}

		/// Returns the world transform matrix of the component.
		virtual Matrix4DRow GetWorldTransform();

		/// Computes the relative transform matrix from the position, size, and rotation.
		virtual void ComputeRelativeTransform();

		/// Returns the relative transform matrix.
		inline Matrix4DRow GetRelativeTransform() const { return mRelativeTransform; }

		/// Returns the relative right vector.
		inline Vector3D RelativeRight() const
		{
			return Vector3D(-mRelativeTransform.mat[0][0], -mRelativeTransform.mat[1][0], -mRelativeTransform.mat[2][0]);
		}

		/// Returns the relative forward vector.
		inline Vector3D RelativeForward() const
		{
			return Vector3D(mRelativeTransform.mat[0][1], mRelativeTransform.mat[1][1], mRelativeTransform.mat[2][1]);
		}

		/// Returns the relative up vector.
		inline Vector3D RelativeUp() const
		{
			return Vector3D(mRelativeTransform.mat[0][2], mRelativeTransform.mat[1][2], mRelativeTransform.mat[2][2]);
		}

		/// Returns the relative position of the component.
		inline Vector3D GetRelativePosition() const { return mRelativePosition; }
		/// Returns the relative size of the component.
		inline Vector3D GetRelativeSize() const { return mRelativeSize; }
		/// Returns the relative rotation as Euler angles, in degrees.
		inline Vector3D GetRelativeRotationEuler() const { return mRelativeRotation.ToEuler(); }
		/// Returns the owner of the component.
		Actor* GetOwner() const;
		/// Returns the world position of the component.
		Vector3D GetWorldPosition() const;
		/// Sets the name of the component.
		void SetName(const std::string& pName) { mComponentName = pName; }
		/// Returns the name of the component.
		inline std::string GetName() const { return mComponentName; }
		/// Returns a copy of the tag list.
		inline std::vector<std::string> GetTag() const { return mComponentTags; }

		/// Sets the parent of the component, or detaches it with nullptr.
		void SetParent(Component* pParent)
		{
			if (mParent)
			{
				auto& siblings = mParent->mChildren;
				std::erase(siblings, this);
			}

			mParent = pParent;

			if (mParent)
			{
				mParent->mChildren.push_back(this);
			}
		}

		/// Adds a child to the component.
		void AddChild(Component* pChild)
		{
			if (!pChild)
				return;
			pChild->SetParent(this);
		}

		/// Removes a child from the component.
		void RemoveChild(Component* pChild)
		{
			if (!pChild || pChild->mParent != this)
				return;
			pChild->SetParent(nullptr);
			std::erase(mChildren, pChild);
		}

		/// Returns the parent of the component, or nullptr if none is set.
		Component* GetParent() const { return mParent; }
		/// Returns the children of the component.
		const std::vector<Component*>& GetChildren() const { return mChildren; }
	};
}
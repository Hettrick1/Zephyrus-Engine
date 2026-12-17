#pragma once

#include "Component.h"
#include "IRenderer.h"
#include <memory>

namespace Zephyrus::ActorComponent
{
	/// Represents a component that defines the area of a navigation grid.
	class NavGridVolumeComponent : public Component
	{
	private:
		/// Represents the private implementation of the navigation grid volume component.
		struct Impl;
		std::unique_ptr<Impl> mImpl;

	public:
		/// Constructs a navigation grid volume component.
		NavGridVolumeComponent(Actor* pOwner);
		/// Destructs the navigation grid volume component.
		virtual ~NavGridVolumeComponent() override;

		void Deserialize(Serialization::IDeserializer& pReader) override;
		void Serialize(Serialization::ISerializer& pWriter) override;

		/// Creates a navigation grid volume component.
		static Component* Create(Actor* pOwner) { return new NavGridVolumeComponent(pOwner); }
		virtual std::vector<PropertyDescriptor> GetProperties() override;

		void OnStart() override;

		/// Returns the half size of the grid.
		Vector3D GetGridHalfSize() const;
		/// Returns the width and height of the agent.
		Vector2D GetAgentSize() const;
		/// Returns the width of the agent.
		float GetAgentWidth() const;
		/// Returns the height of the agent.
		float GetAgentHeight() const;
		/// Returns the number of grid points on each axis.
		Vector2D GetNumberOfPoints() const;

		/// Checks whether the node connections are shown.
		bool GetShowLines() const;
		/// Checks whether the node positions are shown.
		bool GetShowNodePosition() const;
		/// Checks whether the agent collision is shown.
		bool GetShowAgentCollision() const;
	};
}
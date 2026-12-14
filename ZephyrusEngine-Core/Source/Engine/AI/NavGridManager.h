#pragma once

#include "Vector3D.h"
#include "Debug/DebugLine.h"
#include <vector>
#include <map>

namespace Zephyrus::ActorComponent
{
	class NavGridModifierComponent;
	class NavGridVolumeComponent;
}

class ISceneContext;

namespace Zephyrus::AI
{
	/// Represents a node of the navigation grid.
	struct GridNode
	{
		GridNode() = default;
		~GridNode() = default;
		Vector3D nodePosition = Vector3D::zero;
		bool isWalkable = true;

		unsigned gridX = 0u;
		unsigned gridY = 0u;

		std::vector<GridNode*> neighbors;

		/// The path cost from the start node.
		float g = 0.0f;
		/// The estimated cost to the target node.
		float h = 0.0f;
		/// The total cost, g + h.
		float f = 0.0f;
		/// The cost multiplier of the node.
		float weight = 1.0f;

		/// Whether the pathfinding has already processed the node.
		bool isClosed = false;

		/// The previous node in the path.
		GridNode* parent = nullptr;

		/// Returns the distance to another node.
		float GetDistance(GridNode* from)
		{
			return nodePosition.Distance(from->nodePosition);
		}
	};

	/// Represents the manager of the navigation grid and its pathfinding.
	class NavGridManager
	{
	private:
		struct Impl;
		std::unique_ptr<Impl> mImpl;

	public:
		/// Constructs a navigation grid manager.
		explicit NavGridManager(ISceneContext* context);
		/// Destructs the navigation grid manager.
		~NavGridManager();

		/// Adds a volume component.
		void AddVolumeComponent(ActorComponent::NavGridVolumeComponent* pComponent);
		/// Removes a volume component.
		void RemoveVolumeComponent(ActorComponent::NavGridVolumeComponent* pComponent);

		/// Adds a modifier component.
		void AddModifierComponent(ActorComponent::NavGridModifierComponent* pComponent);
		/// Removes a modifier component.
		void RemoveModifierComponent(ActorComponent::NavGridModifierComponent* pComponent);

		/// Computes the grid of the first volume component only.
		/// A list is kept in case a new component is added before the old one is deleted.
		void ComputeGrid();

		/// Returns the node nearest to a world position.
		GridNode* GetNearestNodeFromWorldPosition(const Vector3D& pWorldLocation);

		/// Returns the shortest path between two nodes.
		std::vector<GridNode*> GetShortestPath(GridNode* startNode, GridNode* targetNode);
		/// Smooths a path in place.
		void SmoothPath(std::vector<GridNode*>& inOutPath);

		/// Updates the debug display.
		void UpdateDebug();
	};
}



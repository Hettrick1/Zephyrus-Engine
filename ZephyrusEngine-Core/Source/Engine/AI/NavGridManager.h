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

namespace Zephyrus
{
	class ISceneContext;
}

namespace Zephyrus::AI
{
	/// Represents a node of the navigation grid.
	struct GridNode
	{
		GridNode() = default;
		~GridNode() = default;
		Vector3D NodePosition = Vector3D::zero;
		bool IsWalkable = true;

		unsigned int GridX = 0u;
		unsigned int GridY = 0u;

		std::vector<GridNode*> Neighbors;

		/// The path cost from the start node.
		float GCost = 0.0f;
		/// The estimated cost to the target node.
		float HCost = 0.0f;
		/// The total cost, GCost + HCost.
		float FCost = 0.0f;
		/// The cost multiplier of the node.
		float CostWeight = 1.0f;

		/// Whether the pathfinding has already processed the node.
		bool IsClosed = false;

		/// The previous node in the path.
		GridNode* ParentNode = nullptr;

		/// Returns the distance to another node.
		float GetDistance(GridNode* pFrom)
		{
			return NodePosition.Distance(pFrom->NodePosition);
		}
	};

	/// Represents the manager of the navigation grid and its pathfinding.
	class NavGridManager
	{
	private:
		/// Represents the private implementation of the navigation grid manager.
		struct Impl;
		std::unique_ptr<Impl> mImpl;

	public:
		NavGridManager() = delete;
		/// Constructs a navigation grid manager.
		explicit NavGridManager(ISceneContext* pContext);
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

		/// Returns the nearest walkable node to a world position.
		/// @return The node, or nullptr if no walkable node is found nearby.
		GridNode* GetNearestNodeFromWorldPosition(const Vector3D& pWorldLocation);

		/// Returns the shortest path between two nodes.
		/// If the target is unreachable, the path ends at the closest node found.
		std::vector<GridNode*> GetShortestPath(GridNode* pStartNode, GridNode* pTargetNode);
		/// Removes the nodes of a path that can be skipped in a straight line.
		void SmoothPath(std::vector<GridNode*>& pInOutPath);

		/// Shows or hides the debug elements according to the volume settings.
		void UpdateDebug();
	};
}



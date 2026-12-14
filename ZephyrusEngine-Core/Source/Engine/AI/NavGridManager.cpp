#include "pch.h"
#include "NavGridManager.h"

#include "DebugRenderer.h"
#include "Scenes/Scene.h"
#include "Bullet/PhysicWorld.h"

#include "ISceneContext.h"
#include "Component/AIComponent/NavGridVolumeComponent.h"
#include "Component/AIComponent/NavGridModifierComponent.h"

namespace Zephyrus::AI
{
	/// Represents the private implementation of the navigation grid manager.
	struct NavGridManager::Impl
	{
		Impl() = delete;
		explicit Impl(ISceneContext* context)
			: mContext(context)
		{}

		std::vector<ActorComponent::NavGridVolumeComponent*> mVolumeComponents;
		std::vector<ActorComponent::NavGridModifierComponent*> mModifierComponents;
		/// The nodes of the grid, row by row.
		std::vector<GridNode> mGrid;
		/// The half size of a node, with the half height of the volume as Z.
		Vector3D mStoredNodeSize;

		/// The maximum slope, in degrees, that an agent can climb.
		float mMaxSlopeDeg{ 35.1f };

		unsigned int mNumPointsX{ 0u };
		unsigned int mNumPointsY{ 0u };
		/// The world position of the corner of the grid.
		Vector3D mGridOrigin;

		std::vector<Debug::Debug2DArrow> mDebugArrows;
		std::vector<Debug::DebugBox> mDebugNodePosition;
		std::vector<Debug::DebugBox> mDebugAgentCollision;

		bool mPreviousShowArrow{ true };
		bool mPreviousShowNodePosition{ true };
		bool mPreviousShowAgentCollision{ true };

		ISceneContext* mContext{ nullptr };

		/// The debug renderer group of the node connections.
		int mNodeEdgesDebugArrowIndex{ 1 };
		/// The debug renderer group of the node positions.
		int mNodePositionDebugBoxIndex{ 1 };
		/// The debug renderer group of the agent collisions.
		int mAgentSizeDebugBoxIndex{ 2 };

		/// The nodes waiting to be processed by the pathfinding.
		std::vector<GridNode*> mOpenList;

		/// Shows or hides the node connections.
		void setLineTraceVisibility(Render::DebugRenderer& pDebugRenderer, bool pVisibility);
		/// Shows or hides the node positions.
		void setNodePositionVisibility(Render::DebugRenderer& pDebugRenderer, bool pVisibility);
		/// Shows or hides the agent collisions.
		void setAgentCollisionVisibility(Render::DebugRenderer& pDebugRenderer, bool pVisibility);

		/// Finds the walkable neighbors of a node.
		void checkForNeighbors(Render::DebugRenderer& pDebugRenderer, float pCellSizeX, float pCellSizeY, GridNode& pNode);
		/// Returns the nearest walkable node to a world position.
		GridNode* getNearestNodeFromWorldPosition(const Vector3D& pWorldLocation);
		/// Returns the nodes crossed by a line.
		std::vector<GridNode*> getNodesUnderLine(Vector2D pStart, Vector2D pEnd);
		/// Checks whether an agent can walk in a straight line between two nodes.
		bool isLineOfWalkClear(GridNode* pStart, GridNode* pEnd);
		/// Returns the highest modifier weight at a position.
		float getWeightFromPosition(const Vector3D& pPos) const;

		/// Returns the path that ends at a node by following the parents.
		std::vector<GridNode*> retraceShortestPath(GridNode* pEnd);
	};

	NavGridManager::NavGridManager(ISceneContext* pContext)
		: mImpl(std::make_unique<Impl>(pContext))
	{}

	NavGridManager::~NavGridManager()
	{
		mImpl->mContext = nullptr;
		mImpl->mVolumeComponents.clear();
		mImpl->mGrid.clear();
	}

	void NavGridManager::AddVolumeComponent(ActorComponent::NavGridVolumeComponent* pComponent)
	{
		if (std::ranges::find(mImpl->mVolumeComponents.begin(), mImpl->mVolumeComponents.end(), pComponent) == mImpl->mVolumeComponents.end())
		{
			mImpl->mVolumeComponents.emplace_back(pComponent);
		}
	}

	void NavGridManager::RemoveVolumeComponent(ActorComponent::NavGridVolumeComponent* pComponent)
	{
		std::erase(mImpl->mVolumeComponents, pComponent);
	}

	void NavGridManager::AddModifierComponent(ActorComponent::NavGridModifierComponent* pComponent)
	{
		if (std::ranges::find(mImpl->mModifierComponents.begin(), mImpl->mModifierComponents.end(), pComponent) == mImpl->mModifierComponents.end())
		{
			mImpl->mModifierComponents.emplace_back(pComponent);
		}
	}

	void NavGridManager::RemoveModifierComponent(ActorComponent::NavGridModifierComponent* pComponent)
	{
		std::erase(mImpl->mModifierComponents, pComponent);
	}

	void NavGridManager::ComputeGrid()
	{
		if (mImpl->mVolumeComponents.empty())
			return;

		ZP_EDITOR_INFO("Computing the grid");
		mImpl->mDebugArrows.clear();
		mImpl->mDebugNodePosition.clear();
		mImpl->mDebugAgentCollision.clear();
		// work around for now it is to let the physic world know if I moved a cube i.e.
		mImpl->mContext->GetPhysicsWorld()->Update(0.01f);
		auto navVolume = mImpl->mVolumeComponents[0];
		mImpl->mPreviousShowArrow = navVolume->GetShowLines();
		mImpl->mPreviousShowAgentCollision = navVolume->GetShowAgentCollision();
		mImpl->mPreviousShowNodePosition = navVolume->GetShowNodePosition();

		mImpl->mStoredNodeSize = Vector3D(navVolume->GetGridHalfSize().x / navVolume->GetNumberOfPoints().x, navVolume->GetGridHalfSize().y / navVolume->GetNumberOfPoints().y, navVolume->GetGridHalfSize().z);
		
		mImpl->mNumPointsX = static_cast<int>(navVolume->GetNumberOfPoints().x);
		mImpl->mNumPointsY = static_cast<int>(navVolume->GetNumberOfPoints().y);
		mImpl->mGridOrigin = navVolume->GetWorldPosition() - navVolume->GetGridHalfSize();
		mImpl->mGridOrigin.z = navVolume->GetWorldPosition().z;

		mImpl->mGrid.clear();
		mImpl->mGrid.reserve(mImpl->mNumPointsX * mImpl->mNumPointsY);

		auto debugRenderer = mImpl->mContext->GetRenderer()->GetDebugRenderer();

		debugRenderer->FlushDebugElements();

		for (unsigned int y = 0; y < mImpl->mNumPointsY; ++y) 
		{
			for (unsigned int x = 0; x < mImpl->mNumPointsX; ++x)
			{
				// je fais un big line trace ca me retourne tous les hits
				// je get la normale du hit, si elle est trop horizontale ca veut dire que mon agent pourra pas passer
				// ensuite je fais un box trace dans la direction de la normale de mon hit et d'une longueur de la taille de mon agent
				// Si jamais je ne hit rien c'est que ya rien et je peux ajouter à ma map la node
				
				// une fois toutes les nodes créés, je les parcours toutes et je détermine lesquelles sont accessibles depuis lesquelles 
				// (je regarde la direction entre les 2 et si la pente (h/l) est plus grande qu'un certain nombre je dis qu'il peut pas passer par là)
				// je pense que la slope max sera de 45 degrés
				// la question qui se pose c'est comment faire si ya une rampe pour qu'il doive etre en face pour monter et pas sur les cotés 
				// (il sera bloqué sur les cotés et ca causerait un bug)
				
				Vector2D posXY = Vector2D(mImpl->mGridOrigin.x, mImpl->mGridOrigin.y);
				posXY.x += (x * mImpl->mStoredNodeSize.x * 2) + mImpl->mStoredNodeSize.x;
				posXY.y += (y * mImpl->mStoredNodeSize.y * 2) + mImpl->mStoredNodeSize.y;

				HitResult hit;
				const Vector3D startPos = Vector3D(posXY.x, posXY.y, navVolume->GetWorldPosition().z + mImpl->mStoredNodeSize.z);
				const Vector3D endPos = Vector3D(posXY.x, posXY.y, navVolume->GetWorldPosition().z - mImpl->mStoredNodeSize.z);
				auto ignoreActors = mImpl->mContext->GetActiveScene()->GetAllActorsWithTag("AI");
				mImpl->mContext->GetPhysicsWorld()->LineTrace(startPos, endPos, hit, ignoreActors);

				if (hit.Normal.z < 0.7)
				{
					GridNode node = GridNode();
					node.IsWalkable = false;
					Vector3D nodePos = mImpl->mGridOrigin;
					nodePos.x += (x * mImpl->mStoredNodeSize.x * 2) + mImpl->mStoredNodeSize.x;
					nodePos.y += (y * mImpl->mStoredNodeSize.y * 2) + mImpl->mStoredNodeSize.y;
					nodePos.z = hit.HitPoint.z;
					node.NodePosition = nodePos;
					node.GridX = x;
					node.GridY = y;
					mImpl->mGrid.emplace_back(node);
					continue;
				}

				HitResult hit2;
				Vector3D startPos2 = Vector3D(hit.HitPoint.x, hit.HitPoint.y, hit.HitPoint.z + navVolume->GetAgentHeight() + 0.4f);
				const Vector3D extents2 = Vector3D(navVolume->GetAgentWidth(), navVolume->GetAgentWidth(), navVolume->GetAgentHeight());
				std::vector<Actor*> actorsToIgnore = { hit.HitActor };
				actorsToIgnore.insert(actorsToIgnore.end(), ignoreActors.begin(), ignoreActors.end());

				if (mImpl->mContext->GetPhysicsWorld()->BoxOverlap(startPos2, extents2, hit2, actorsToIgnore))
				{
					GridNode node = GridNode();
					node.IsWalkable = false;
					Vector3D nodePos = mImpl->mGridOrigin;
					nodePos.x += (x * mImpl->mStoredNodeSize.x * 2) + mImpl->mStoredNodeSize.x;
					nodePos.y += (y * mImpl->mStoredNodeSize.y * 2) + mImpl->mStoredNodeSize.y;
					nodePos.z = hit.HitPoint.z;
					node.NodePosition = nodePos;
					node.GridX = x;
					node.GridY = y;
					mImpl->mGrid.emplace_back(node);

					Debug::DebugBox box1 = Debug::DebugBox(startPos2, extents2, hit2, Vector3D(1.0f, 1.0f, 0.0f));
					if (navVolume->GetShowAgentCollision())
					{
						mImpl->mContext->GetRenderer()->GetDebugRenderer()->AddDebugBox(box1, mImpl->mAgentSizeDebugBoxIndex);
					}
					mImpl->mDebugAgentCollision.push_back(box1);

					continue;
				}

				GridNode node = GridNode();
				node.IsWalkable = true;
				Vector3D nodePos = mImpl->mGridOrigin;
				nodePos.x += (x * mImpl->mStoredNodeSize.x * 2) + mImpl->mStoredNodeSize.x;
				nodePos.y += (y * mImpl->mStoredNodeSize.y * 2) + mImpl->mStoredNodeSize.y;
				nodePos.z = hit.HitPoint.z;

				const float weight = mImpl->getWeightFromPosition(nodePos);

				Vector3D color = Vector3D(0.0f, 0.0f, 1.0f);

				if (weight > 1.0f && weight <= 3.0f)
				{
					color = Vector3D(1.0f, 1.0f, 0.0f);
				}
				else if (weight > 3.0f && weight <= 5.0f)
				{
					color = Vector3D(1.0f, 0.5f, 0.0f);
				}
				else if(weight > 5.0f)
				{
					color = Vector3D(1.0f, 0.0f, 0.0f);
				}

				node.NodePosition = nodePos;
				node.GridX = x;
				node.GridY = y;
				node.CostWeight = weight;

				Debug::DebugBox box = Debug::DebugBox(node.NodePosition, 0.1f, hit, color);
				if (navVolume->GetShowNodePosition())
				{
					debugRenderer->AddDebugBox(box, mImpl->mNodePositionDebugBoxIndex);
				}
				mImpl->mDebugNodePosition.push_back(box);
				mImpl->mGrid.emplace_back(node);
			}
		}

		for (auto& node : mImpl->mGrid)
		{
			if (!node.IsWalkable)
				continue;
			mImpl->checkForNeighbors(*debugRenderer, mImpl->mStoredNodeSize.x, mImpl->mStoredNodeSize.y, node);
		}
	}

	GridNode* NavGridManager::GetNearestNodeFromWorldPosition(const Vector3D& pWorldLocation)
	{
		return mImpl->getNearestNodeFromWorldPosition(pWorldLocation);
	}

	std::vector<GridNode*> NavGridManager::GetShortestPath(GridNode* pStartNode, GridNode* pTargetNode)
	{
		if (!pStartNode || !pTargetNode) 
			return {};

		for (auto& node : mImpl->mGrid) 
		{
			node.GCost = zpMaths::INFINITY_POS;
			node.FCost = zpMaths::INFINITY_POS;
			node.ParentNode = nullptr;
			node.IsClosed = false;
		}

		mImpl->mOpenList.clear();

		pStartNode->GCost = 0;
		pStartNode->HCost = pStartNode->GetDistance(pTargetNode);
		pStartNode->FCost = pStartNode->HCost;

		mImpl->mOpenList.push_back(pStartNode);

		GridNode* closestNode = pStartNode;
		float minH = pStartNode->HCost;

		while (!mImpl->mOpenList.empty()) 
		{
			// search for the smallest f
			int indexTemp = 0;
			for (int i = 1; i < mImpl->mOpenList.size(); i++) {
				if (mImpl->mOpenList[i]->FCost < mImpl->mOpenList[indexTemp]->FCost) 
				{
					indexTemp = i;
				}
			}

			GridNode* currentNode = mImpl->mOpenList[indexTemp];

			// save the current node if it is the closest to the target point for now
			if (currentNode->HCost < minH) {
				minH = currentNode->HCost;
				closestNode = currentNode;
			}

			// if the current node is also the target we stop the search
			if (currentNode == pTargetNode) 
			{
				return mImpl->retraceShortestPath(currentNode);
			}

			// the current node can no longer be in the open list
			mImpl->mOpenList.erase(mImpl->mOpenList.begin() + indexTemp);
			currentNode->IsClosed = true;

			// check the neighbors and calculate their ghf
			for (GridNode* neighbor : currentNode->Neighbors) 
			{
				// already processed
				if (neighbor->IsClosed)
					continue;

				float tentativeG = currentNode->GCost + (currentNode->GetDistance(neighbor) * neighbor->CostWeight);

				// the new g is lower than the one we had
				if (tentativeG < neighbor->GCost) 
				{
					neighbor->ParentNode = currentNode;
					neighbor->GCost = tentativeG;
					neighbor->HCost = neighbor->GetDistance(pTargetNode);
					neighbor->FCost = neighbor->GCost + neighbor->HCost;

					// first time that we visit this node
					if (std::find(mImpl->mOpenList.begin(), mImpl->mOpenList.end(), neighbor) == mImpl->mOpenList.end()) 
					{
						mImpl->mOpenList.push_back(neighbor);
					}
				}
			}
		}

		// target node unreachable, return the path till the closest node found
		ZP_EDITOR_WARN("Target unreachable. Pathfinding to closest possible node.");
		return mImpl->retraceShortestPath(closestNode);
	}

	void NavGridManager::SmoothPath(std::vector<GridNode*>& pInOutPath)
	{
		if (pInOutPath.size() < 3) return;

		int current = 0;
		while (current + 2 < pInOutPath.size()) {
			GridNode* start = pInOutPath[current];
			GridNode* lookAhead = pInOutPath[current + 2];

			if (mImpl->isLineOfWalkClear(start, lookAhead)) {
				pInOutPath.erase(pInOutPath.begin() + current + 1);
			}
			else {
				current++;
			}
		}
	}
	
	void NavGridManager::UpdateDebug()
	{
		if (mImpl->mGrid.empty() || mImpl->mVolumeComponents.empty())
			return;
		
		auto debugRenderer = mImpl->mContext->GetRenderer()->GetDebugRenderer();
		auto navVolume = mImpl->mVolumeComponents[0];

		mImpl->setLineTraceVisibility(*debugRenderer, navVolume->GetShowLines());
		mImpl->setNodePositionVisibility(*debugRenderer, navVolume->GetShowNodePosition());
		mImpl->setAgentCollisionVisibility(*debugRenderer, navVolume->GetShowAgentCollision());
	}

	void NavGridManager::Impl::setLineTraceVisibility(Render::DebugRenderer& pDebugRenderer, bool pVisibility)
	{
		if (!pVisibility && mPreviousShowArrow)
		{
			pDebugRenderer.FlushDebugLines(mNodeEdgesDebugArrowIndex);
			mPreviousShowArrow = false;
		}
		if (pVisibility && !mPreviousShowArrow && !mDebugArrows.empty())
		{
			for (const auto& arrow : mDebugArrows)
			{
				pDebugRenderer.AddDebugArrow(arrow, mNodeEdgesDebugArrowIndex);
			}
			mPreviousShowArrow = true;
		}
	}

	void NavGridManager::Impl::setNodePositionVisibility(Render::DebugRenderer& pDebugRenderer, bool pVisibility)
	{
		if (!pVisibility && mPreviousShowNodePosition)
		{
			pDebugRenderer.FlushDebugBoxes(mNodeEdgesDebugArrowIndex);
			mPreviousShowNodePosition = false;
		}

		if (pVisibility && !mPreviousShowNodePosition && !mDebugNodePosition.empty())
		{
			for (const auto& box : mDebugNodePosition)
			{
				pDebugRenderer.AddDebugBox(box, mNodeEdgesDebugArrowIndex);
			}
			mPreviousShowNodePosition = true;
		}
	}

	void NavGridManager::Impl::setAgentCollisionVisibility(Render::DebugRenderer& pDebugRenderer, bool pVisibility)
	{
		if (!pVisibility && mPreviousShowAgentCollision)
		{
			pDebugRenderer.FlushDebugBoxes(mAgentSizeDebugBoxIndex);
			mPreviousShowAgentCollision = false;
		}

		if (pVisibility && !mPreviousShowAgentCollision && !mDebugAgentCollision.empty())
		{
			for (const auto& box : mDebugAgentCollision)
			{
				pDebugRenderer.AddDebugBox(box, mAgentSizeDebugBoxIndex);
			}
			mPreviousShowAgentCollision = true;
		}
	}
	void NavGridManager::Impl::checkForNeighbors(Render::DebugRenderer& pDebugRenderer, float pCellSizeX, float pCellSizeY, GridNode& pNode)
	{
		const int dirs[8][2] =
		{
			{1, 0}, {0, 1}, {-1, 0}, {0, -1},
			{1, 1}, {-1, -1}, {1, -1}, {-1, 1},
		};
		for (auto dir : dirs)
		{
			int nx = pNode.GridX + dir[0];
			int ny = pNode.GridY + dir[1];

			if (nx >= 0 && nx < (int)mNumPointsX && ny >= 0 && ny < (int)mNumPointsY) {
				int neighborIndex = ny * (int)mNumPointsX + nx;
				GridNode& neighbor = mGrid[neighborIndex];

				if (!neighbor.IsWalkable)
					continue;

				Vector3D direction = pNode.NodePosition - neighbor.NodePosition;

				Vector3D upDirection = Vector3D::unitZ;

				float riseMagnitude = Vector3D::Dot(direction, upDirection);

				Vector3D riseVector = riseMagnitude * upDirection;

				float runMagnitude = (direction - riseVector).Length();

				float angleDegrees = zpMaths::ToDeg(zpMaths::ATan2(riseMagnitude, runMagnitude));

				if (zpMaths::Abs(angleDegrees) >= mMaxSlopeDeg)
					continue;

				HitResult hit;
				const float height = pNode.NodePosition.z + 0.2f;
				const Vector3D startHit = Vector3D(pNode.NodePosition.x, pNode.NodePosition.y, height);
				const Vector3D endHit = Vector3D(neighbor.NodePosition.x * 0.9f, neighbor.NodePosition.y * 0.9f, height);

				mContext->GetPhysicsWorld()->LineTrace(startHit, endHit, hit, mContext->GetActiveScene()->GetAllActorsWithTag("AI"));

				if (hit.HasHit && zpMaths::Abs(hit.Normal.z) < 0.7)
					continue;

				pNode.Neighbors.push_back(&neighbor);

				const Vector3D startPos = Vector3D(pNode.NodePosition.x, pNode.NodePosition.y, pNode.NodePosition.z + 0.1f);
				const Vector3D endPos = Vector3D(neighbor.NodePosition.x, neighbor.NodePosition.y, neighbor.NodePosition.z + 0.1f);
				Debug::Debug2DArrow arrow = Debug::Debug2DArrow(startPos, endPos, Vector3D(1.0f, 0.7f, 0.0f));
				if (mVolumeComponents[0]->GetShowLines())
				{
					pDebugRenderer.AddDebugArrow(arrow, mNodeEdgesDebugArrowIndex);
					mDebugArrows.push_back(arrow);
				}
			}
		}
	}

	GridNode* NavGridManager::Impl::getNearestNodeFromWorldPosition(const Vector3D& pWorldLocation)
	{
		if (mGrid.empty())
			return nullptr;

		auto gridRelativePosition = pWorldLocation - mGridOrigin;
		GridNode* nearestNode = nullptr;

		int centerX = static_cast<int>(gridRelativePosition.x / (mStoredNodeSize.x * 2));
		int centerY = static_cast<int>(gridRelativePosition.y / (mStoredNodeSize.y * 2));

		centerX = zpMaths::Clamp(centerX, 0, static_cast<int>(mNumPointsX - 1));
		centerY = zpMaths::Clamp(centerY, 0, static_cast<int>(mNumPointsY - 1));

		int nodeIndex = centerY * mNumPointsX + centerX;
		nearestNode = &mGrid[nodeIndex];

		GridNode* startNode = &mGrid[centerY * mNumPointsX + centerX];
		if (startNode && startNode->IsWalkable) {
			return startNode;
		}

		int maxRadius = std::max(mNumPointsX, mNumPointsY);

		for (int radius = 1; radius < maxRadius; ++radius) {
			for (int y = -radius; y <= radius; ++y) {
				for (int x = -radius; x <= radius; ++x) {

					if (std::abs(x) != radius && std::abs(y) != radius) continue;

					int testX = centerX + x;
					int testY = centerY + y;

					if (testX >= 0 && testX < (int)mNumPointsX &&
						testY >= 0 && testY < (int)mNumPointsY) {

						GridNode* testNode = &mGrid[testY * mNumPointsX + testX];
						if (testNode && testNode->IsWalkable) {
							return testNode;
						}
					}
				}
			}
			if (radius > 10) break;
		}

		return nullptr;
	}

	std::vector<GridNode*> NavGridManager::Impl::getNodesUnderLine(Vector2D pStart, Vector2D pEnd)
	{
		std::vector<GridNode*> nodes;

		float nodeSizeX = mStoredNodeSize.x * 2.0f;
		float nodeSizeY = mStoredNodeSize.y * 2.0f;

		int x = static_cast<int>(std::floor((pStart.x - mGridOrigin.x) / nodeSizeX));
		int y = static_cast<int>(std::floor((pStart.y - mGridOrigin.y) / nodeSizeY));
		int x2 = static_cast<int>(std::floor((pEnd.x - mGridOrigin.x) / nodeSizeX));
		int y2 = static_cast<int>(std::floor((pEnd.y - mGridOrigin.y) / nodeSizeY));

		x = zpMaths::Clamp(x, 0, (int)mNumPointsX - 1);
		y = zpMaths::Clamp(y, 0, (int)mNumPointsY - 1);
		x2 = zpMaths::Clamp(x2, 0, (int)mNumPointsX - 1);
		y2 = zpMaths::Clamp(y2, 0, (int)mNumPointsY - 1);

		int dx = abs(x2 - x);
		int dy = abs(y2 - y);
		int sx = (x < x2) ? 1 : -1;
		int sy = (y < y2) ? 1 : -1;
		int err = dx - dy;

		// this is actually a mix between supercover and bresenham algorithm.
		// but after some tests, this algorithm works better than the real supercover one.

		while (true)
		{
			int index = y * mNumPointsX + x;

			if (index >= 0 && index < (int)mGrid.size())
			{
				nodes.push_back(&mGrid[index]);

				Debug::DebugBox box(mGrid[index].NodePosition, 0.15f);
				mContext->GetRenderer()->GetDebugRenderer()->AddDebugBox(box, 10);
			}

			if (x == x2 && y == y2) break;

			int e2 = 2 * err;
			if (e2 > -dy)
			{
				err -= dy;
				x += sx;
			}
			if (e2 < dx)
			{
				err += dx;
				y += sy;
			}
		}

		return nodes;
	}

	bool NavGridManager::Impl::isLineOfWalkClear(GridNode* pStart, GridNode* pEnd)
	{
		auto nodesUnderLine = getNodesUnderLine(pStart->NodePosition.xy(), pEnd->NodePosition.xy());

		for (size_t i = 0; i < nodesUnderLine.size(); ++i)
		{
			float diffHeight = 0.0f;
			float diffWeight = 0.0f;
			if (i > 0)
			{
				diffHeight = nodesUnderLine[i]->NodePosition.z - nodesUnderLine[i - 1]->NodePosition.z;
				diffWeight = nodesUnderLine[i]->CostWeight - nodesUnderLine[i - 1]->CostWeight;
			}

			if (!nodesUnderLine[i] || !nodesUnderLine[i]->IsWalkable || zpMaths::Abs(diffHeight) > 0.3f || zpMaths::Abs(diffWeight) != 0.0f)
			{
				return false;
			}
		}
		return true;
	}

	float NavGridManager::Impl::getWeightFromPosition(const Vector3D& pPos) const
	{
		float weight = 1.0f;
		for (auto modifier : mModifierComponents)
		{
			if (modifier->IsPointInsideVolume(pPos))
			{
				const float tempWeight = modifier->GetWeight();
				if (weight < tempWeight)
				{
					weight = tempWeight;
				}
			}
		}
		return weight;
	}

	std::vector<GridNode*> NavGridManager::Impl::retraceShortestPath(GridNode* pEnd)
	{
		std::vector<GridNode*> pathNode;
		GridNode* temp = pEnd;
		while (temp != nullptr)
		{
			pathNode.push_back(temp);
			temp = temp->ParentNode;
		}
		std::reverse(pathNode.begin(), pathNode.end());
		return pathNode;
	}
}

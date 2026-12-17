#include "pch.h"
#include "NavGridVolumeComponent.h"
#include "AI/NavGridManager.h"
#include "DebugRenderer.h"

namespace Zephyrus::ActorComponent
{
	/// Represents the private implementation of the navigation grid volume component.
	struct NavGridVolumeComponent::Impl
	{
		Impl() = default;

		Vector3D mGridHalfSize{ 20.0f, 20.0f, 50.0f };
		/// The number of grid points on each axis.
		Vector2D mNumberOfPoint = { 20.0f, 20.0f };
		float mAgentWidth{ 0.8f };
		float mAgentHeight{ 1.5f };
		bool mShowNodeConnections{ false };
		bool mShowNodePos{ true };
		bool mShowAgentCollision{ false };
		/// The persistent debug box currently drawn, kept to remove it later.
		Debug::PersistentDebugBox mDebugBoxBackup = Debug::PersistentDebugBox(Matrix4DRow::Identity, Vector3D(0.0, 0.0, 1.0));
	};

	NavGridVolumeComponent::NavGridVolumeComponent(Actor* pOwner)
		: Component(pOwner, "NavGridVolumeComponent"), mImpl(std::make_unique<Impl>())
	{
		mOwner->GetSceneContext()->GetNavGridManager()->AddVolumeComponent(this);
	}

	NavGridVolumeComponent::~NavGridVolumeComponent()
	{
		mOwner->GetSceneContext()->GetNavGridManager()->RemoveVolumeComponent(this);
		mOwner->GetSceneContext()->GetRenderer()->GetDebugRenderer()->RemovePersistantDebugBox(mImpl->mDebugBoxBackup);
	}

	void NavGridVolumeComponent::Deserialize(Serialization::IDeserializer& pReader)
	{
		Component::Deserialize(pReader);
		if (auto gridSize = pReader.ReadVector3D("gridSize"))
		{
			mImpl->mGridHalfSize = *gridSize;
		}
		if (auto nbOfPoints = pReader.ReadVector2D("nbOfPoints"))
		{
			mImpl->mNumberOfPoint = *nbOfPoints;
		}
		if (auto agentWidth = pReader.ReadFloat("agentWidth"))
		{
			mImpl->mAgentWidth = *agentWidth;
		}
		if (auto agentHeight = pReader.ReadFloat("agentHeight"))
		{
			mImpl->mAgentHeight = *agentHeight;
		}
		if (auto showNodeConnections = pReader.ReadBool("showNodeConnections"))
		{
			mImpl->mShowNodeConnections = *showNodeConnections;
		}
		if (auto showNodePosition = pReader.ReadBool("showNodePosition"))
		{
			mImpl->mShowNodePos = *showNodePosition;
		}
		if (auto showAgentCollision = pReader.ReadBool("showAgentCollision"))
		{
			mImpl->mShowAgentCollision = *showAgentCollision;
		}

		Matrix4DRow wt;
		wt = Matrix4DRow::CreateScale(mImpl->mGridHalfSize * 2.0f);
		wt *= Matrix4DRow::CreateTranslation(GetWorldPosition());

		Debug::PersistentDebugBox box = Debug::PersistentDebugBox(wt, Vector3D(0.0, 0.0, 1.0));

		mOwner->GetSceneContext()->GetRenderer()->GetDebugRenderer()->AddPersistantDebugBox(box);
		mImpl->mDebugBoxBackup = box;
	}

	void NavGridVolumeComponent::Serialize(Serialization::ISerializer& pWriter)
	{
		Component::BeginSerialize(pWriter);
		pWriter.WriteVector3D("gridSize", mImpl->mGridHalfSize);
		pWriter.WriteVector2D("nbOfPoints", mImpl->mNumberOfPoint);
		pWriter.WriteFloat("agentWidth", mImpl->mAgentWidth);
		pWriter.WriteFloat("agentHeight", mImpl->mAgentHeight);
		pWriter.WriteBool("showNodeConnections", mImpl->mShowNodeConnections);
		pWriter.WriteBool("showNodePosition", mImpl->mShowNodePos);
		pWriter.WriteBool("showAgentCollision", mImpl->mShowAgentCollision);
		Component::EndSerialize(pWriter);
	}

	std::vector<PropertyDescriptor> NavGridVolumeComponent::GetProperties()
	{
		std::function<void()> computeCallback = [&]()
			{
				mOwner->GetSceneContext()->GetNavGridManager()->ComputeGrid();
			};

		const bool condition = mImpl->mGridHalfSize.x > 0 && mImpl->mGridHalfSize.y > 0 && mImpl->mAgentWidth > 0 && mImpl->mAgentHeight > 0;
		
		// TODO : Move this debug box somewhere else
		Matrix4DRow wt;

		wt = Matrix4DRow::CreateScale(mImpl->mGridHalfSize * 2.0f);
		wt *= Matrix4DRow::CreateTranslation(GetWorldPosition());

		Debug::PersistentDebugBox box = Debug::PersistentDebugBox(wt, Vector3D(0.0, 0.0, 1.0));

		if (box != mImpl->mDebugBoxBackup)
		{
			mOwner->GetSceneContext()->GetRenderer()->GetDebugRenderer()->RemovePersistantDebugBox(mImpl->mDebugBoxBackup);
			mOwner->GetSceneContext()->GetRenderer()->GetDebugRenderer()->AddPersistantDebugBox(box);
			mImpl->mDebugBoxBackup = box;
		}

		return
		{
			{ "Grid Size : ", &mImpl->mGridHalfSize, PropertyType::Vec3},
			{ "Points Quantity : ", &mImpl->mNumberOfPoint, PropertyType::Vec2},
			{ "Agent Width : ", &mImpl->mAgentWidth, PropertyType::Float},
			{ "Agent Height : ", &mImpl->mAgentHeight, PropertyType::Float},
			{ "Compute Grid : ", nullptr, PropertyType::Button, Callback(computeCallback, "Compute") | Condition(condition)},
			{ "Show line trace : ", &mImpl->mShowNodeConnections, PropertyType::Bool},
			{ "Show position : ", &mImpl->mShowNodePos, PropertyType::Bool},
			{ "Show Agent loc : ", &mImpl->mShowAgentCollision, PropertyType::Bool},
		};
	}

	void NavGridVolumeComponent::OnStart()
	{
		
	}

	Vector3D NavGridVolumeComponent::GetGridHalfSize() const { return mImpl->mGridHalfSize; }
	Vector2D NavGridVolumeComponent::GetAgentSize() const { return Vector2D{ mImpl->mAgentWidth, mImpl->mAgentHeight }; }
	float NavGridVolumeComponent::GetAgentWidth() const { return mImpl->mAgentWidth; }
	float NavGridVolumeComponent::GetAgentHeight() const { return mImpl->mAgentHeight; }
	Vector2D NavGridVolumeComponent::GetNumberOfPoints() const { return mImpl->mNumberOfPoint; }

	bool NavGridVolumeComponent::GetShowLines() const { return mImpl->mShowNodeConnections; }
	bool NavGridVolumeComponent::GetShowNodePosition() const { return mImpl->mShowNodePos; }
	bool NavGridVolumeComponent::GetShowAgentCollision() const { return mImpl->mShowAgentCollision; }
}

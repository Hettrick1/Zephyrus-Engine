#pragma once
#include "Interface/IMesh.h"
#include "Maths.h"
#include "RenderComponent.h"

namespace Zephyrus::Assets
{
	class ITexture2D;
}

using Zephyrus::Assets::IMesh;

namespace Zephyrus::ActorComponent
{
	/// Represents a component that renders a mesh.
	class MeshComponent : public RenderComponent
	{
	protected:
		IMesh* mMesh{ nullptr };
	public:
		/// Constructs a mesh component.
		MeshComponent(Actor* pOwner, const std::string& pName);
		/// Destructs the mesh component.
		virtual ~MeshComponent() override = default;

		void Deserialize(Serialization::IDeserializer& pReader) override;
		void Serialize(Serialization::ISerializer& pWriter) override;

		/// Creates a mesh component.
		static Component* Create(Actor* pOwner) { return new MeshComponent(pOwner, "MeshComponent"); }

		void OnStart() override;
		void OnEnd() override;
		virtual std::vector<PropertyDescriptor> GetProperties() override;

		virtual void Draw(const Zephyrus::Render::IRenderer& pRenderer) override;

		/// Sets the mesh of the component.
		virtual void SetMesh(IMesh* pMesh);

		/// Returns the mesh of the component.
		inline IMesh* GetMesh() const { return mMesh; }
	};
}

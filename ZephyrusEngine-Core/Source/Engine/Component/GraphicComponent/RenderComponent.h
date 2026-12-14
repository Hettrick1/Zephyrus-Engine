#pragma once

#include "Component.h"
#include "Material/MaterialInstance.h"
#include "Maths.h"
#include "IRenderer.h"

namespace Zephyrus::ActorComponent
{
	/// Represents the base class of components drawn with a material.
	class RenderComponent : public Component
	{
	protected:
		Material::MaterialInstance mMaterial;
	public:
		/// Constructs a render component.
		RenderComponent(Actor* pOwner, const std::string& pName, const std::string& pDefaultMat);
		/// Destructs the render component.
		virtual ~RenderComponent() override = default;

		virtual void Deserialize(Serialization::IDeserializer& pReader) override;
		virtual void Serialize(Serialization::ISerializer& pWriter) override;

		/// Draws the component.
		virtual void Draw(const Zephyrus::Render::IRenderer& pRenderer) = 0;
		/// Returns the base material.
		inline Material::IMaterial* GetMaterial() const { return mMaterial.GetBaseMaterial(); }
		/// Returns a reference of the material instance.
		inline Material::MaterialInstance& GetMaterialInstance() { return mMaterial; }
		/// Sets the base material.
		void SetMaterial(Material::IMaterial* pNewMaterial);
	};

}
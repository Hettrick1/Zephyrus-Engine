#pragma once
#include "Component.h"
#include "Maths.h"
#include "Interface/ICubeMapTexture.h"
#include "Interface/IShader.h"
#include "Interface/ITexture2D.h"
#include "Interface/IShaderProgram.h"
#include "RenderComponent.h"

namespace Zephyrus::Assets 
{
	class IMesh;
}

using Zephyrus::Render::ShaderType;

namespace Zephyrus::ActorComponent
{
	/// Represents a sky sphere or skybox rendered in the scene.
	class SkySphereComponent : public RenderComponent
	{
	protected:
		Assets::IMesh* mMesh{ nullptr };
		/// Whether the sky is a sphere rather than a skybox.
		bool mIsSphere{ false };
		std::vector<std::string> mTexturesPaths;

	public:
		/// Constructs a sky sphere component.
		SkySphereComponent(Actor* pOwner);
		/// Destructs the sky sphere component.
		virtual ~SkySphereComponent() override = default;

		void OnStart() override;
		void OnEnd() override;

		void Deserialize(Serialization::IDeserializer& pReader) override;
		void Serialize(Serialization::ISerializer& pWriter) override;
		/// Creates a sky sphere component.
		static Component* Create(Actor* pOwner) { return new SkySphereComponent(pOwner); }

		void Draw(const Zephyrus::Render::IRenderer& pRenderer) override;

		std::vector<PropertyDescriptor> GetProperties() override;

		/// Sets the texture paths of the sky.
		void SetTexturePaths(const std::vector<std::string>& pTexturesPaths);

		/// Returns the mesh of the sky.
		inline Assets::IMesh* GetMesh() const { return mMesh; }
		/// Checks whether the sky is a sphere.
		inline bool GetIsSphere() const { return mIsSphere; }
	};

}
#pragma once
#include "IRenderer.h"
#include "Interface/ITexture2D.h"
#include "RenderComponent.h"

namespace Zephyrus::ActorComponent
{
	/// Represents a component that renders a 2D sprite.
	class SpriteComponent : public RenderComponent
	{
	protected:
		Assets::ITexture2D* mTexture{ nullptr };
		int mDrawOrder{ 0 };
		int mTexWidth{ 0 };
		int mTexHeight{ 0 };
		int mTexWidthOverride{ 0 };
		int mTexHeightOverride{ 0 };
		bool mCullOff{ false };
		float aspectRatio{ 0.0f };
		float aspectRatioInv{ 0.0f };
	public:
		/// Constructs a sprite component.
		SpriteComponent(Actor* pOwner, const std::string& pName);
		/// Destructs the sprite component.
		virtual ~SpriteComponent() override;

		virtual void Update() override;
		virtual void OnEnd() override;

		virtual std::vector<PropertyDescriptor> GetProperties() override;

		void Deserialize(Serialization::IDeserializer& pReader) override;
		void Serialize(Serialization::ISerializer& pWriter) override;

		/// Creates a sprite component.
		static Component* Create(Actor* pOwner) { return new SpriteComponent(pOwner, "SpriteComponent"); }

		/// Sets the texture of the sprite.
		virtual void SetTexture(Assets::ITexture2D* pTexture);

		virtual void Draw(const Zephyrus::Render::IRenderer& pRenderer) override;

		/// Sets whether culling is turned off.
		void SetCullOff(bool pCull);
		Matrix4DRow GetWorldTransform() override;

		/// Sets the draw order of the sprite.
		void SetDrawOrder(const int pOrder);

		/// Returns the texture of the sprite.
		inline Assets::ITexture2D* GetTexture() { return mTexture; }
		/// Returns the draw order of the sprite.
		inline int GetDrawOrder() const { return mDrawOrder; }
		/// Returns the width of the texture.
		inline int GetTexWidth() const { return mTexWidth; }
		/// Returns the height of the texture.
		inline int GetTexHeight() const { return mTexHeight; }
	};

}

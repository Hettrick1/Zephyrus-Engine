#pragma once

#include "SpriteComponent.h"

namespace Zephyrus::ActorComponent
{
	/// Represents an animated sprite made of a sequence of textures.
	class FlipbookComponent : public SpriteComponent
	{
	private:
		std::vector<Assets::ITexture2D* > mAnimationTextures;
		float mCurrentFrame{ 0.0f };
		float mAnimationFps{ 0.0f };
		bool mIsLooping{ false };
		bool mPlayOnce{ false };
		bool mHasFinished{ false };
		bool mCanPlay{ false };
		bool mCanPlayPending{ false };
	public:
		/// Constructs a flipbook component.
		FlipbookComponent(Actor* pOwner, int pDrawOrder = 100);
		/// Destructs the flipbook component.
		virtual ~FlipbookComponent();
		FlipbookComponent() = delete;
		FlipbookComponent(const FlipbookComponent&) = delete;
		FlipbookComponent& operator=(const FlipbookComponent&) = delete;

		void OnStart() override;
		void OnEnd() override;
		std::vector<PropertyDescriptor> GetProperties() override;

		void Deserialize(Serialization::IDeserializer& pReader) override;
		void Serialize(Serialization::ISerializer& pWriter) override;

		/// Creates a flipbook component.
		static Component* Create(Actor* pOwner) { return new FlipbookComponent(pOwner); }

		/// Sets the textures of the animation.
		void SetAnimationTextures(const std::vector<Assets::ITexture2D*>& pTextures);
		/// Adds a texture to the animation.
		void AddAnimationTexture(Assets::ITexture2D* pTexture);
		/// Sets the animation frame rate, in frames per second.
		void SetAnimationFps(float pFps);
		/// Plays the animation from the beginning.
		void PlayAnimation();

		/// Enables or disables the animation playback.
		void SetCanPlay(bool pCanPlay);
		/// Sets whether the animation loops.
		void SetIsLooping(bool pLooping);

		void Update() override;

		/// Checks whether the animation has ended.
		inline bool IsAnimationEnded() const { return mHasFinished; }
		/// Returns the animation frame rate, in frames per second.
		inline float GetAnimationFps() const { return mAnimationFps; }
	};

}
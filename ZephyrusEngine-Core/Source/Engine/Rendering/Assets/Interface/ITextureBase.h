#pragma once

#include <cstdint>
#include <string>

namespace Zephyrus::Assets
{
	/// Defines the types of a texture.
	enum class TextureType
	{
		Texture2D = 0,
		Cubemap = 1,
	};

	/// Represents the base class of the textures.
	class ITextureBase
	{
	public:
		/// Destructs the texture.
		virtual ~ITextureBase() = default;
		/// Returns the width of the texture.
		virtual int GetWidth() const = 0;
		/// Returns the height of the texture.
		virtual int GetHeight() const = 0;
		/// Binds the texture to a slot.
		virtual void Bind(unsigned int pSlot = 0) const = 0;
		/// Unbinds the texture from a slot.
		virtual void Unbind(unsigned int pSlot = 0) const = 0;
		/// Returns the handle of the texture.
		virtual uint64_t GetHandle() const = 0;

		/// Returns the type of the texture.
		virtual TextureType GetType() const = 0;
		/// Sets the type of the texture.
		virtual void SetType(TextureType pNewType) = 0;
	};
}
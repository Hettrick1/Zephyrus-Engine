#pragma once

#include "../Interface/IShader.h"

namespace Zephyrus::Render 
{
	/// Represents an OpenGL shader.
	class ShaderOpenGL : public IShader
	{
	protected:
		std::string mCode;
		unsigned int mId{ 0u };
		ShaderType mType{ ShaderType::VERTEX };
		std::string mShaderFileId;

	public:
		/// Constructs a shader.
		ShaderOpenGL() = default;
		/// Constructs a shader from its ID, code, and type.
		ShaderOpenGL(int pId, const std::string& pCode, ShaderType pShaderType);
		/// Destructs the shader.
		~ShaderOpenGL() override;

		void Load(const std::string& pFileName, const std::string& id, ShaderType pShaderType) override;

		void Unload() override;

		inline int GetID() const override { return mId; }
		inline std::string GetShaderFileId() const override { return mShaderFileId; }

		std::string& GetCode() override;

		inline ShaderType GetShaderType() const override { return mType; }
	};
}

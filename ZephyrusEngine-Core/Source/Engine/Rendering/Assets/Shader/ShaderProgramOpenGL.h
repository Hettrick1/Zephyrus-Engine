#pragma once

#include "glew.h"

#include "Interface/IShaderProgram.h"

namespace Zephyrus::Render 
{
	/// Represents an OpenGL shader program.
	class ShaderProgram : public IShaderProgram
	{
	private:
		unsigned int mId{ 0 };
		uint8_t mShaderProgramType{ 0 };

	public:
		/// Constructs a shader program.
		ShaderProgram() = default;
		void Unload() override;

		void Compose(std::vector<IShader*>& pShaders) override;

		inline unsigned int GetID() const override { return mId; }
		inline uint8_t GetShaderType() const override { return mShaderProgramType; }
		void Use();

		void setFloat(const GLchar* name, GLfloat value) override;
		void setInteger(const GLchar* name, GLint value) override;
		void setVector2f(const GLchar* name, GLfloat x, GLfloat y) override;
		void setVector2f(const GLchar* name, const Vector2D& value) override;
		void setVector3f(const GLchar* name, GLfloat x, GLfloat y, GLfloat z) override;
		void setVector3f(const GLchar* name, const Vector3D& value) override;
		void setVector4f(const GLchar* name, GLfloat x, GLfloat y, GLfloat z, GLfloat w) override;
		void setVector4f(const GLchar* name, const Vector4D& value) override;
		void setMatrix4(const GLchar* name, const Matrix4D& matrix) override;
		void setMatrix4Row(const GLchar* name, const Matrix4DRow& matrix) override;
	};
}
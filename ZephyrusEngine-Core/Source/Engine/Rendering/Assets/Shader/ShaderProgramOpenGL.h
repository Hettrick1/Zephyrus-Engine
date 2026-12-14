#pragma once

#include "glew.h"

#include "Interface/IShaderProgram.h"

namespace Zephyrus::Render 
{
	/// Represents an OpenGL shader program.
	class ShaderProgram : public IShaderProgram
	{
	private:
		unsigned int mId{ 0u };
		uint8_t mShaderProgramType{ 0 };

	public:
		/// Constructs a shader program.
		ShaderProgram() = default;
		void Unload() override;

		void Compose(std::vector<IShader*>& pShaders) override;

		inline unsigned int GetID() const override { return mId; }
		inline uint8_t GetShaderType() const override { return mShaderProgramType; }
		void Use();

		void SetFloat(const GLchar* pName, GLfloat pValue) override;
		void SetInteger(const GLchar* pName, GLint pValue) override;
		void SetVector2f(const GLchar* pName, GLfloat pX, GLfloat pY) override;
		void SetVector2f(const GLchar* pName, const Vector2D& pValue) override;
		void SetVector3f(const GLchar* pName, GLfloat pX, GLfloat pY, GLfloat pZ) override;
		void SetVector3f(const GLchar* pName, const Vector3D& pValue) override;
		void SetVector4f(const GLchar* pName, GLfloat pX, GLfloat pY, GLfloat pZ, GLfloat pW) override;
		void SetVector4f(const GLchar* pName, const Vector4D& pValue) override;
		void SetMatrix4(const GLchar* pName, const Matrix4D& pValue) override;
		void SetMatrix4Row(const GLchar* pName, const Matrix4DRow& pValue) override;
	};
}
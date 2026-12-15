#pragma once

#include "Matrix4DRow.h"
#include "Matrix4D.h"
#include "Vector2D.h"
#include "Vector3D.h"
#include "Vector4D.h"

#include "Interface/IShader.h"

#include <vector>
#include <stdint.h>

namespace Zephyrus::ShaderProgramType 
{
	/// Defines the bit flags of the shader types of a program.
	enum Type 
	{
		VERTEX = 1 << 0,
		FRAGMENT = 1 << 1,
		TESSELLATION_CONTROL = 1 << 2,
		TESSELLATION_EVALUATION = 1 << 3,
		GEOMETRY = 1 << 4
	};

	/// Returns a mask with a shader type added.
	inline uint8_t operator + (uint8_t& a, Type& b) {
		return a | static_cast<uint8_t>(b);
	}

	/// Returns a mask with a shader type removed.
	inline uint8_t operator - (uint8_t& a, Type& b) {
		return a & ~static_cast<uint8_t>(b);
	}

	/// Adds a shader type to a mask.
	inline void operator += (uint8_t& a, Type b) {
		a |= static_cast<uint8_t>(b);
	}

	/// Removes a shader type from a mask.
	inline void operator -= (uint8_t& a, Type b) {
		a &= ~static_cast<uint8_t>(b);;
	}
}

namespace Zephyrus::Render 
{
	/// Represents a shader program.
	class IShaderProgram
	{
	public:
		/// Destructs the shader program.
		virtual ~IShaderProgram() = default;
		/// Unloads the shader program from the GPU memory.
		virtual void Unload() = 0;
		
		/// Composes the shader program from a list of shaders.
		virtual void Compose(std::vector<IShader*>& pShaders) = 0;
		 
		/// Returns the OpenGL ID of the shader program.
		virtual inline unsigned int GetID() const = 0;
		/// Returns the shader types of the program as a mask.
		virtual inline uint8_t GetShaderType() const = 0;
		/// Activates the shader program.
		virtual void Use() = 0;
		
		/// Sets a float uniform.
		virtual void setFloat(const char* pName, float pValue) = 0;
		/// Sets an integer uniform.
		virtual void setInteger(const char* pName, int pValue) = 0;
		/// Sets a vec2 uniform from two floats.
		virtual void setVector2f(const char* pName, float pX, float pY) = 0;
		/// Sets a vec2 uniform from a Vector2D.
		virtual void setVector2f(const char* pName, const Vector2D& pValue) = 0;
		/// Sets a vec3 uniform from three floats.
		virtual void setVector3f(const char* pName, float pX, float pY, float pZ) = 0;
		/// Sets a vec3 uniform from a Vector3D.
		virtual void setVector3f(const char* pName, const Vector3D& pValue) = 0;
		/// Sets a vec4 uniform from four floats.
		virtual void setVector4f(const char* pName, float pX, float pY, float pZ, float pW) = 0;
		/// Sets a vec4 uniform from a Vector4D.
		virtual void setVector4f(const char* pName, const Vector4D& pValue) = 0;
		/// Sets a mat4 uniform from a column-major matrix.
		virtual void setMatrix4(const char* pName, const Matrix4D& pValue) = 0;
		/// Sets a mat4 uniform from a row-major matrix.
		virtual void setMatrix4Row(const char* pName, const Matrix4DRow& pValue) = 0;
	}; 
}
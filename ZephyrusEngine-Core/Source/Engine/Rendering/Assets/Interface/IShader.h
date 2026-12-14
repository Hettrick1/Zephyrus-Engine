#pragma once

#include <string>
#include <fstream>


namespace Zephyrus::Render 
{
	/// Defines the types of a shader.
	enum class ShaderType {
		VERTEX,
		FRAGMENT,
		TESSELLATION_CONTROL,
		TESSELLATION_EVALUATION,
		GEOMETRY
	};

	/// Converts a shader type to its file extension.
	inline std::string ShaderTypeToExtensionStr(ShaderType type)
	{
		switch (type)
		{
		case ShaderType::VERTEX:
			return ".vert";
		case ShaderType::FRAGMENT:
			return ".frag";
		case ShaderType::TESSELLATION_CONTROL:
			return ".tesc";
		case ShaderType::TESSELLATION_EVALUATION:
			return ".tese";
		case ShaderType::GEOMETRY:
			return ".geom";
		}
		return "";
	}

	/// Represents a shader.
	class IShader
	{
	public:
		/// Destructs the shader.
		virtual ~IShader() = default;

		/// Loads a shader from a file.
		virtual void Load(const std::string& pFileName, const std::string& pFileId, ShaderType pShaderType) = 0;
		/// Unloads the shader.
		virtual void Unload() = 0;
		/// Returns the graphics API ID of the shader.
		virtual int GetID() const = 0;
		/// Returns the asset ID of the shader.
		virtual std::string GetShaderFileId() const = 0;
		/// Returns the source code of the shader.
		virtual std::string& GetCode() = 0;
		/// Returns the type of the shader.
		virtual ShaderType GetShaderType() const = 0;
	};
}
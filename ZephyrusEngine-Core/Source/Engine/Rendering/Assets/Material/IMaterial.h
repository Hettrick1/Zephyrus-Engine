#pragma once

#include "Interface/IShaderProgram.h"
#include "Interface/ITextureBase.h"
#include "Property/PropertyDescriptor.h"

#include "JSONUtils.h"
#include <unordered_map>
#include <string>

namespace Zephyrus::Material
{
    class IBaseMaterialListener;
    
    /// Represents a set of shaders, textures, and properties used to draw.
    class IMaterial
    {
    public:
        /// Destructs the material.
        virtual ~IMaterial() = default;

        /// Sets the vertex shader.
        virtual void SetVertexShader(Render::IShader* pShader) = 0;
        /// Sets the fragment shader.
        virtual void SetFragmentShader(Render::IShader* pShader) = 0;
        /// Sets the tessellation control shader.
        virtual void SetTessControlShader(Render::IShader* pShader) = 0;
        /// Sets the tessellation evaluation shader.
        virtual void SetTessEvalShader(Render::IShader* pShader) = 0;
        /// Sets the geometry shader.
        virtual void SetGeometryShader(Render::IShader* pShader) = 0;

        /// Rebuilds the shader program from the shaders.
        virtual void RebuildShaderProgram() = 0;

        /// Returns the shader program.
        virtual Render::IShaderProgram* GetShaderProgram() = 0;

        /// Sets the texture of a uniform.
        virtual void SetTexture(const std::string& pUniformName, Assets::ITextureBase* pTexture) = 0;

        /// Sets a float property.
        virtual void SetProperty(const std::string& pUniformName, float pValue) = 0;
        /// Sets a integer property.
        virtual void SetProperty(const std::string& pUniformName, int pValue) = 0;
        /// Sets a vec2 property.
        virtual void SetProperty(const std::string& pUniformName, const Vector2D& pValue) = 0;
        /// Sets a vec3 property.
        virtual void SetProperty(const std::string& pUniformName, const Vector3D& pValue) = 0;
        /// Sets a vec4 property.
        virtual void SetProperty(const std::string& pUniformName, const Vector4D& pValue) = 0;
        /// Sets a mat4 property.
        virtual void SetProperty(const std::string& pUniformName, const Matrix4DRow& pValue) = 0;
        /// Removes a property.
        virtual void RemoveProperty(const std::string& pUniformName) = 0;

        /// Returns the float properties.
        virtual std::vector<std::pair<std::string, float>> GetFloatProperties() = 0;
        /// Returns the integer properties.
        virtual std::vector<std::pair<std::string, int>> GetIntProperties() = 0;
        /// Returns the vec2 properties.
        virtual std::vector<std::pair<std::string, Vector2D>> GetVec2Properties() = 0;
        /// Returns the vec3 properties.
        virtual std::vector<std::pair<std::string, Vector3D>> GetVec3Properties() = 0;
        /// Returns the vec4 properties.
        virtual std::vector<std::pair<std::string, Vector4D>> GetVec4Properties() = 0;
        /// Returns the mat4 properties.
        virtual std::vector<std::pair<std::string, Matrix4DRow>> GetMatrix4Properties() = 0;
        /// Returns the texture properties.
        virtual std::vector<std::pair<std::string, Assets::ITextureBase*>> GetTextureProperties() = 0;

        /// Applies the material before drawing.
        virtual void Use(const Matrix4DRow* pTransform = nullptr, const Matrix4DRow* pViewProj = nullptr) = 0;

        /// Serializes the material.
        virtual void Serialize(Serialization::ISerializer& pWriter) const = 0;
        /// Deserializes the material.
        virtual void Deserialize(Serialization::IDeserializer& pReader) = 0;

        /// Returns the properties of the material.
        virtual std::vector<PropertyDescriptor> GetProperties() = 0;

        /// Sets the file ID of the material.
        virtual void SetMaterialFileId(const std::string& pFileId) = 0;
        /// Returns the file path of the material.
        virtual std::string GetFilePath() const = 0;
        /// Returns the file ID of the material.
        virtual std::string GetMaterialFileId() const = 0;

        /// Saves the material to its file.
        virtual void Save() const = 0;

        /// Adds a listener to the material changes.
        virtual void AddMaterialListener(IBaseMaterialListener* pListener) = 0;
        /// Removes a listener from the material changes.
        virtual void RemoveMaterialListener(IBaseMaterialListener* pListener) = 0;
    };
}
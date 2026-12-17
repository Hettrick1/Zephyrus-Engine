#pragma once

#include "JSONUtils.h"
#include "Material/IMaterial.h"
#include "IBaseMaterialListener.h"

#include <map>

namespace Zephyrus::Material
{
    /// Represents a material with its own property overrides.
    class MaterialInstance : public IBaseMaterialListener
    {
    private:
        IMaterial* mBaseMaterial{ nullptr };
        std::map<std::string, float> mFloatOverrides;
        std::map<std::string, int> mIntOverrides;
        std::map<std::string, Vector2D> mVector2DOverrides;
        std::map<std::string, Vector3D> mVector3DOverrides;
        std::map<std::string, Vector4D> mVector4DOverrides;
        std::map<std::string, Matrix4DRow> mMatrix4DOverrides;
        std::map<std::string, Assets::ITextureBase*> mTextureOverrides;

    public:
        /// Constructs a material instance.
        MaterialInstance() = default;
        /// Destructs the material instance.
        ~MaterialInstance() override;

        /// Copies the material instance.
        MaterialInstance(const MaterialInstance& pOther);
        /// Assigns the material instance.
        MaterialInstance& operator=(const MaterialInstance& pOther);

        /// Sets the base material.
        void SetMaterial(IMaterial* pNewMaterial);
        /// Clears an override.
        void ClearOverride(const std::string& pUniformName);
        /// Clears all the overrides.
        void ClearOverrides();

        /// Overrides a texture.
        void SetTexture(const std::string& pUniformName, Assets::ITextureBase* pTexture);
        /// Overrides a float property.
        void SetFloat(const std::string& pUniformName, float pValue);
        /// Overrides a integer property.
        void SetInt(const std::string& pUniformName, int pValue);
        /// Overrides a vec2 property.
        void SetVector2D(const std::string& pUniformName, const Vector2D& pValue);
        /// Overrides a vec3 property.
        void SetVector3D(const std::string& pUniformName, const Vector3D& pValue);
        /// Overrides a vec4 property.
        void SetVector4D(const std::string& pUniformName, const Vector4D& pValue);
        /// Overrides a mat4 property.
        void SetMatrix4DRow(const std::string& pUniformName, const Matrix4DRow& pValue);

        /// Applies the base material with the overrides.
        void Use(const Matrix4DRow* pTransform = nullptr, const Matrix4DRow* pViewProj = nullptr);

        /// Serializes the material instance.
        void Serialize(Serialization::ISerializer& pWriter) const;
        /// Deserializes the material instance.
        void Deserialize(Serialization::IDeserializer& pReader);

        /// Returns the float overrides.
        inline std::map<std::string, float> GetFloatOverrides() const { return mFloatOverrides; }
        /// Returns the integer overrides.
        inline std::map<std::string, int> GetIntOverrides() const { return mIntOverrides; }
        /// Returns the vec2 overrides.
        inline std::map<std::string, Vector2D> GetVec2Overrides() const { return mVector2DOverrides; }
        /// Returns the vec3 overrides.
        inline std::map<std::string, Vector3D> GetVec3Overrides() const { return mVector3DOverrides; }
        /// Returns the vec4 overrides.
        inline std::map<std::string, Vector4D> GetVec4Overrides() const { return mVector4DOverrides; }
        /// Returns the mat4 overrides.
        inline std::map<std::string, Matrix4DRow> GetMatrix4Overrides() const { return mMatrix4DOverrides; }
        /// Returns the texture overrides.
        inline std::map<std::string, Assets::ITextureBase*> GetTextureOverrides() const { return mTextureOverrides; }

        /// Returns the base material.
        inline IMaterial* GetBaseMaterial() const { return mBaseMaterial; }

        void UpdateMaterial() override;

        template<typename T>
        /// Rebuilds a container from the base properties, keeping the existing overrides.
        void UpdateProperties(std::map<std::string, T>& pContainer, const std::vector<std::pair<std::string, T>>& pProperties)
        {
            std::map<std::string, T> tempContainer;
            for (auto& [name, value] : pProperties)
            {
                if (pContainer.contains(name))
                {
                    tempContainer[name] = pContainer[name];
                    continue;
                }
                tempContainer[name] = value;
            }
            pContainer = tempContainer;
        }
    };
}

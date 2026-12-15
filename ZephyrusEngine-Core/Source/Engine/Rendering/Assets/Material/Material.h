#pragma once

#include "Interface/ITextureBase.h"
#include "IMaterial.h"
#include <unordered_map>
#include <utility>

namespace Zephyrus::Material
{
	/// Represents the default implementation of a material.
	class Material : public IMaterial
	{
	private:
		Render::IShader* mVertShader{ nullptr };
		Render::IShader* mFragShader{ nullptr };
		Render::IShader* mTescShader{ nullptr };
		Render::IShader* mTeseShader{ nullptr };
		Render::IShader* mGeomShader{ nullptr };

		Render::IShaderProgram* mShaderProgram{ nullptr };

		std::vector<std::pair<std::string, Assets::ITextureBase*>> mTextures;
		std::vector<std::pair<std::string, int>> mIntProperties;
		std::vector<std::pair<std::string, float>> mfloatProperties;
		std::vector<std::pair<std::string, Vector2D>> mVec2Properties;
		std::vector<std::pair<std::string, Vector3D>> mVec3Properties;
		std::vector<std::pair<std::string, Vector4D>> mVec4Properties;
		std::vector<std::pair<std::string, Matrix4DRow>> mMat4Properties;

		std::string mMaterialFileId{ "" };

		std::vector<IBaseMaterialListener*> mListeners;

	public:

		/// Constructs a material.
		Material();
		/// Destructs the material.
		~Material() override;

		void SetVertexShader(Render::IShader* pShader) override;
		void SetFragmentShader(Render::IShader* pShader) override;
		void SetTessControlShader(Render::IShader* pShader) override;
		void SetTessEvalShader(Render::IShader* pShader) override;
		void SetGeometryShader(Render::IShader* pShader) override;

		void RebuildShaderProgram() override;

		inline Render::IShaderProgram* GetShaderProgram() override { return mShaderProgram; }

		template<typename T>
		/// Updates a property, or adds it and removes any property of another type with the same name.
		void UpdateOrAddProperty(std::vector<std::pair<std::string, T>>& pContainer, const std::string& pName, const T& pValue)
		{
			auto it = std::find_if(pContainer.begin(), pContainer.end(),
				[&pName](const auto& pair) { return pair.first == pName; });

			if (it != pContainer.end())
			{
				it->second = pValue;
			}
			else
			{
				RemoveProperty(pName);
				pContainer.emplace_back(pName, pValue);
			}
		}

		void SetTexture(const std::string& pUniformName, Assets::ITextureBase* pTexture) override;

		void SetProperty(const std::string& pUniformName, float pValue) override;
		void SetProperty(const std::string& pUniformName, int pValue) override;
		void SetProperty(const std::string& pUniformName, const Vector2D& pValue) override;
		void SetProperty(const std::string& pUniformName, const Vector3D& pValue) override;
		void SetProperty(const std::string& pUniformName, const Vector4D& pValue) override;
		void SetProperty(const std::string& pUniformName, const Matrix4DRow& pValue) override;
		void RemoveProperty(const std::string& pUniformName) override;

		inline std::vector<std::pair<std::string, float>> GetFloatProperties() override { return mfloatProperties; }
		inline std::vector<std::pair<std::string, int>> GetIntProperties() override { return mIntProperties; }
		inline std::vector<std::pair<std::string, Vector2D>> GetVec2Properties() override { return mVec2Properties; }
		inline std::vector<std::pair<std::string, Vector3D>> GetVec3Properties() override { return mVec3Properties; }
		inline std::vector<std::pair<std::string, Vector4D>> GetVec4Properties() override { return mVec4Properties; }
		inline std::vector<std::pair<std::string, Matrix4DRow>> GetMatrix4Properties() override { return mMat4Properties; }
		inline std::vector<std::pair<std::string, Assets::ITextureBase*>> GetTextureProperties() override { return mTextures; }

		void Use(const Matrix4DRow* pTransform = nullptr, const Matrix4DRow* pViewProj = nullptr) override;

		void Serialize(Serialization::ISerializer& pWriter) const override;
		void Deserialize(Serialization::IDeserializer& pReader) override;

		std::vector<PropertyDescriptor> GetProperties() override;

		inline std::string GetFilePath() const override;
		std::string GetMaterialFileId() const override { return mMaterialFileId; }
		void SetMaterialFileId(const std::string& pFileId) override;

		void Save() const override;

		void AddMaterialListener(IBaseMaterialListener* pListener) override;
		void RemoveMaterialListener(IBaseMaterialListener* pListener) override;
	};
}

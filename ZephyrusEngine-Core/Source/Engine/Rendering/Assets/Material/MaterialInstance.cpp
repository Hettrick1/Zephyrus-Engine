#include "pch.h"
#include "MaterialInstance.h"
#include "Interface/ITexture2D.h"
#include "Interface/ICubeMapTexture.h"
#include "AssetsManager.h"

namespace Zephyrus::Material
{
	MaterialInstance::~MaterialInstance()
	{
		if (mBaseMaterial)
		{
			mBaseMaterial->RemoveMaterialListener(this);
			mBaseMaterial = nullptr;
		}
	}

	MaterialInstance::MaterialInstance(const MaterialInstance& pOther)
		: mBaseMaterial(pOther.mBaseMaterial)
		, mFloatOverrides(pOther.mFloatOverrides)
		, mIntOverrides(pOther.mIntOverrides)
		, mVector2DOverrides(pOther.mVector2DOverrides)
		, mVector3DOverrides(pOther.mVector3DOverrides)
		, mVector4DOverrides(pOther.mVector4DOverrides)
		, mMatrix4DOverrides(pOther.mMatrix4DOverrides)
		, mTextureOverrides(pOther.mTextureOverrides)
	{
		if (mBaseMaterial)
			mBaseMaterial->AddMaterialListener(this);
	}

	MaterialInstance& MaterialInstance::operator=(const MaterialInstance& pOther)
	{
		if (this == &pOther)
			return *this;

		if (mBaseMaterial)
			mBaseMaterial->RemoveMaterialListener(this);

		mBaseMaterial = pOther.mBaseMaterial;
		mFloatOverrides = pOther.mFloatOverrides;
		mIntOverrides = pOther.mIntOverrides;
		mVector2DOverrides = pOther.mVector2DOverrides;
		mVector3DOverrides = pOther.mVector3DOverrides;
		mVector4DOverrides = pOther.mVector4DOverrides;
		mMatrix4DOverrides = pOther.mMatrix4DOverrides;
		mTextureOverrides = pOther.mTextureOverrides;

		if (mBaseMaterial)
			mBaseMaterial->AddMaterialListener(this);

		return *this;
	}

	void MaterialInstance::SetMaterial(IMaterial* pNewMaterial)
	{
		if (mBaseMaterial)
		{
			mBaseMaterial->RemoveMaterialListener(this);
		}
		mBaseMaterial = pNewMaterial;
		mBaseMaterial->AddMaterialListener(this);
		ClearOverrides();

		if (!mBaseMaterial)
			return;

		// --- FLOAT ---
		for (auto& [name, value] : mBaseMaterial->GetFloatProperties())
		{
			mFloatOverrides[name] = value;
		}

		// --- INT ---
		for (auto& [name, value] : mBaseMaterial->GetIntProperties())
		{
			mIntOverrides[name] = value;
		}

		// --- VECTOR2 ---
		for (auto& [name, value] : mBaseMaterial->GetVec2Properties())
		{
			mVector2DOverrides[name] = value;
		}

		// --- VECTOR3 ---
		for (auto& [name, value] : mBaseMaterial->GetVec3Properties())
		{
			mVector3DOverrides[name] = value;
		}

		// --- VECTOR4 ---
		for (auto& [name, value] : mBaseMaterial->GetVec4Properties())
		{
			mVector4DOverrides[name] = value;
		}

		// --- MATRIX4D ---
		for (auto& [name, value] : mBaseMaterial->GetMatrix4Properties())
			mMatrix4DOverrides[name] = value;

		// --- TEXTURE ---
		for (auto& [name, texture] : mBaseMaterial->GetTextureProperties())
			mTextureOverrides[name] = texture;
	}

	void MaterialInstance::ClearOverride(const std::string& pUniformName)
	{
		mFloatOverrides.erase(pUniformName);
		mIntOverrides.erase(pUniformName);
		mVector2DOverrides.erase(pUniformName);
		mVector3DOverrides.erase(pUniformName);
		mVector4DOverrides.erase(pUniformName);
		mMatrix4DOverrides.erase(pUniformName);
		mTextureOverrides.erase(pUniformName);
	}

	void MaterialInstance::ClearOverrides()
	{
		mFloatOverrides.clear();
		mIntOverrides.clear();
		mVector2DOverrides.clear();
		mVector3DOverrides.clear();
		mVector4DOverrides.clear();
		mMatrix4DOverrides.clear();
		mTextureOverrides.clear();
	}

	void MaterialInstance::SetTexture(const std::string& pUniformName, Assets::ITextureBase* pTexture)
	{
		mTextureOverrides[pUniformName] = pTexture;
	}

	void MaterialInstance::SetFloat(const std::string& pUniformName, float pValue)
	{
		mFloatOverrides[pUniformName] = pValue;
	}

	void MaterialInstance::SetInt(const std::string& pUniformName, int pValue)
	{
		mIntOverrides[pUniformName] = pValue;
	}

	void MaterialInstance::SetVector2D(const std::string& pUniformName, const Vector2D& pValue)
	{
		mVector2DOverrides[pUniformName] = pValue;
	}

	void MaterialInstance::SetVector3D(const std::string& pUniformName, const Vector3D& pValue)
	{
		mVector3DOverrides[pUniformName] = pValue;
	}

	void MaterialInstance::SetVector4D(const std::string& pUniformName, const Vector4D& pValue)
	{
		mVector4DOverrides[pUniformName] = pValue;
	}

	void MaterialInstance::SetMatrix4DRow(const std::string& pUniformName, const Matrix4DRow& pValue)
	{
		mMatrix4DOverrides[pUniformName] = pValue;
	}

	void MaterialInstance::Use(const Matrix4DRow* pTransform, const Matrix4DRow* pViewProj)
	{
		if (!mBaseMaterial) return;
		mBaseMaterial->Use(pTransform, pViewProj);

		auto shaderProgram = mBaseMaterial->GetShaderProgram();

		for (auto& [name, value] : mFloatOverrides)
		{
			shaderProgram->SetFloat(name.c_str(), value);
		}
		for (auto& [name, value] : mIntOverrides)
		{
			shaderProgram->SetInteger(name.c_str(), value);
		}
		for (auto& [name, value] : mVector2DOverrides)
		{
			shaderProgram->SetVector2f(name.c_str(), value);
		}
		for (auto& [name, value] : mVector3DOverrides)
		{
			shaderProgram->SetVector3f(name.c_str(), value);
		}
		for (auto& [name, value] : mVector4DOverrides)
		{
			shaderProgram->SetVector4f(name.c_str(), value);
		}
		for (auto& [name, value] : mMatrix4DOverrides)
		{
			shaderProgram->SetMatrix4Row(name.c_str(), value);
		}

		int slot = 0;
		for (auto& [name, tex] : mTextureOverrides)
		{
			tex->Bind(slot);
			++slot;
		}
	}

	void MaterialInstance::Serialize(Serialization::ISerializer& pWriter) const
	{
		pWriter.BeginObject("materialInstance");

		pWriter.WriteString("baseMaterial", mBaseMaterial ? mBaseMaterial->GetMaterialFileId() : "");

		if (!mTextureOverrides.empty())
		{
			pWriter.BeginArray("textures");

			for (auto& [name, tex] : mTextureOverrides)
			{
				pWriter.BeginObject();

				pWriter.WriteString("name", name);

				if (auto tex2D = dynamic_cast<Assets::ITexture2D*>(tex))
				{
					pWriter.WriteString("type", "Texture2D");
					pWriter.WriteString("path", tex2D->GetTextureFileId());
				}
				else if (auto cubemap = dynamic_cast<Assets::ICubeMapTexture*>(tex))
				{
					pWriter.WriteString("type", "Cubemap");
					pWriter.BeginArray("paths");
					for (auto& facePath : cubemap->GetFaceFileIds())
						pWriter.PushString(facePath);
					pWriter.EndArray();
				}
				else
				{
					pWriter.WriteString("type", "Unknown");
				}

				pWriter.EndObject();
			}

			pWriter.EndArray();
		}

		// --- Float properties ---
		if (!mFloatOverrides.empty())
		{
			pWriter.BeginArray("floatProperties");
			for (auto& [name, value] : mFloatOverrides)
			{
				pWriter.BeginObject();
				pWriter.WriteString("name", name);
				pWriter.WriteFloat("value", value);
				pWriter.EndObject();
			}
			pWriter.EndArray();
		}

		// --- Int properties ---
		if (!mIntOverrides.empty())
		{
			pWriter.BeginArray("intProperties");
			for (auto& [name, value] : mIntOverrides)
			{
				pWriter.BeginObject();
				pWriter.WriteString("name", name);
				pWriter.WriteInt("value", value);
				pWriter.EndObject();
			}
			pWriter.EndArray();
		}

		// --- Vec2 properties ---
		if (!mVector2DOverrides.empty())
		{
			pWriter.BeginArray("vec2Properties");
			for (auto& [name, value] : mVector2DOverrides)
			{
				pWriter.BeginObject();
				pWriter.WriteString("name", name);
				pWriter.WriteVector2D("value", value);
				pWriter.EndObject();
			}
			pWriter.EndArray();
		}

		// --- Vec3 properties ---
		if (!mVector3DOverrides.empty())
		{
			pWriter.BeginArray("vec3Properties");
			for (auto& [name, value] : mVector3DOverrides)
			{
				pWriter.BeginObject();
				pWriter.WriteString("name", name);
				pWriter.WriteVector3D("value", value);
				pWriter.EndObject();
			}
			pWriter.EndArray();
		}

		// --- Vec4 properties ---
		if (!mVector4DOverrides.empty())
		{
			pWriter.BeginArray("vec4Properties");
			for (auto& [name, value] : mVector4DOverrides)
			{
				pWriter.BeginObject();
				pWriter.WriteString("name", name);
				pWriter.WriteVector4D("value", value);
				pWriter.EndObject();
			}
			pWriter.EndArray();
		}

		// --- Mat4 properties ---
		if (!mMatrix4DOverrides.empty())
		{
			pWriter.BeginArray("mat4Properties");
			for (auto& [name, value] : mMatrix4DOverrides)
			{
				pWriter.BeginObject();
				pWriter.WriteString("name", name);
				pWriter.WriteMatrice4DRow("value", value);
				pWriter.EndObject();
			}
			pWriter.EndArray();
		}
		pWriter.EndObject();
	}

	void MaterialInstance::Deserialize(Serialization::IDeserializer& pReader)
	{
		// --- Textures ---
		if (pReader.BeginObjectArray("textures"))
		{
			while (pReader.NextObjectElement())
			{
				auto nameOpt = pReader.ReadString("name");
				auto typeOpt = pReader.ReadString("type");
				if (!nameOpt.has_value() || !typeOpt.has_value())
					continue;

				const std::string& name = nameOpt.value();
				const std::string& type = typeOpt.value();

				if (type == "Texture2D")
				{
					auto pathOpt = pReader.ReadString("path");
					if (pathOpt.has_value())
					{
						if (auto tex = Assets::AssetsManager::GetInstance().LoadTexture(*pathOpt))
						{
							mTextureOverrides[name] = tex;
						}
					}
				}
				else if (type == "Cubemap")
				{
					auto facesOpt = pReader.ReadArrayString("paths");
					if (facesOpt.has_value() && facesOpt->size() == 6)
					{
						std::string cubeKey;
						for (auto& path : facesOpt.value())
							cubeKey += path;

						auto tex = Assets::AssetsManager::GetInstance().LoadCubemap(facesOpt.value(), cubeKey);
						if (tex)
							mTextureOverrides[name] = tex;
					}
				}
				else
				{
					ZP_CORE_WARN("Unknown texture type found while deserializing material instance:" + type);
				}
			}

			pReader.EndObjectArray();
		}

		// --- Float properties ---
		if (pReader.BeginObjectArray("floatProperties"))
		{
			while (pReader.NextObjectElement())
			{
				auto nameOpt = pReader.ReadString("name");
				auto valueOpt = pReader.ReadFloat("value");
				if (nameOpt && valueOpt)
					mFloatOverrides[nameOpt.value()] = valueOpt.value();
			}
			pReader.EndObjectArray();
		}

		// --- Int properties ---
		if (pReader.BeginObjectArray("intProperties"))
		{
			while (pReader.NextObjectElement())
			{
				auto nameOpt = pReader.ReadString("name");
				auto valueOpt = pReader.ReadInt("value");
				if (nameOpt && valueOpt)
					mIntOverrides[nameOpt.value()] = valueOpt.value();
			}
			pReader.EndObjectArray();
		}

		// --- Vec2 properties ---
		if (pReader.BeginObjectArray("vec2Properties"))
		{
			while (pReader.NextObjectElement())
			{
				auto nameOpt = pReader.ReadString("name");
				auto valueOpt = pReader.ReadVector2D("value");
				if (nameOpt && valueOpt)
					mVector2DOverrides[nameOpt.value()] = valueOpt.value();
			}
			pReader.EndObjectArray();
		}

		// --- Vec3 properties ---
		if (pReader.BeginObjectArray("vec3Properties"))
		{
			while (pReader.NextObjectElement())
			{
				auto nameOpt = pReader.ReadString("name");
				auto valueOpt = pReader.ReadVector3D("value");
				if (nameOpt && valueOpt)
					mVector3DOverrides[nameOpt.value()] = valueOpt.value();
			}
			pReader.EndObjectArray();
		}

		// --- Vec4 properties ---
		if (pReader.BeginObjectArray("vec4Properties"))
		{
			while (pReader.NextObjectElement())
			{
				auto nameOpt = pReader.ReadString("name");
				auto valueOpt = pReader.ReadVector4D("value");
				if (nameOpt && valueOpt)
					mVector4DOverrides[nameOpt.value()] = valueOpt.value();
			}
			pReader.EndObjectArray();
		}

		// --- Mat4 properties ---
		if (pReader.BeginObjectArray("mat4Properties"))
		{
			while (pReader.NextObjectElement())
			{
				auto nameOpt = pReader.ReadString("name");
				auto valueOpt = pReader.ReadMatrix4DRow("value");
				if (nameOpt && valueOpt)
					mMatrix4DOverrides[nameOpt.value()] = valueOpt.value();
			}
			pReader.EndObjectArray();
		}
	}

	void MaterialInstance::UpdateMaterial()
	{
		if (!mBaseMaterial)
			return;

		// --- FLOAT ---
		UpdateProperties(mFloatOverrides, mBaseMaterial->GetFloatProperties());

		// --- INT ---
		UpdateProperties(mIntOverrides, mBaseMaterial->GetIntProperties());

		// --- VECTOR2 ---
		UpdateProperties(mVector2DOverrides, mBaseMaterial->GetVec2Properties());

		// --- VECTOR3 ---
		UpdateProperties(mVector3DOverrides, mBaseMaterial->GetVec3Properties());

		// --- VECTOR4 ---
		UpdateProperties(mVector4DOverrides, mBaseMaterial->GetVec4Properties());

		// --- TEXTURE ---
		std::map<std::string, Assets::ITextureBase*> tempContainer;
		for (auto& [name, value] : mBaseMaterial->GetTextureProperties())
		{
			if (mTextureOverrides.contains(name) && mTextureOverrides[name]->GetType() == value->GetType())
			{
				tempContainer[name] = mTextureOverrides[name];
				continue;
			}
			tempContainer[name]  = value;
		}
		mTextureOverrides = tempContainer;
	}
}

#include "pch.h"
#include "Material.h"

#include "AssetsManager.h"
#include "IBaseMaterialListener.h"
#include "Interface/ICubeMapTexture.h"
#include "Interface/ITexture2D.h"

namespace Zephyrus::Material
{
	Material::Material()
	{
	}
	Material::~Material()
	{
		mVertShader = nullptr;
		mFragShader = nullptr;
		mTescShader = nullptr;
		mTeseShader = nullptr;
		mGeomShader = nullptr;

		mShaderProgram = nullptr;

		mTextures.clear();

		mIntProperties.clear();
		mfloatProperties.clear();
		mVec2Properties.clear();
		mVec3Properties.clear();
		mVec4Properties.clear();
		mMat4Properties.clear();
		
		mListeners.clear();
	}
	void Material::SetVertexShader(Render::IShader* pShader)
	{
		if (!pShader) return;
		mVertShader = pShader;
		RebuildShaderProgram();
	}
	void Material::SetFragmentShader(Render::IShader* pShader)
	{
		if (!pShader) return;
		mFragShader = pShader;
		RebuildShaderProgram();
	}
	void Material::SetTessControlShader(Render::IShader* pShader)
	{
		mTescShader = pShader;
		RebuildShaderProgram();
	}
	void Material::SetTessEvalShader(Render::IShader* pShader)
	{
		mTeseShader = pShader;
		RebuildShaderProgram();
	}
	void Material::SetGeometryShader(Render::IShader* pShader)
	{
		mGeomShader = pShader;
		RebuildShaderProgram();
	}
	void Material::RebuildShaderProgram()
	{
		std::vector<Render::IShader*> shaders;

		if (!mVertShader || !mFragShader)
		{
			ZP_CORE_ERROR("You need a vertex and a fragment shader !");
			return;
		}
		shaders.push_back(mVertShader);
		if (mTescShader && mTeseShader)
		{
			shaders.push_back(mTescShader);
			shaders.push_back(mTeseShader);
		}
		if (mGeomShader)
		{
			shaders.push_back(mGeomShader);
		}
		shaders.push_back(mFragShader);

		std::string programName;
		for (auto s : shaders)
		{
			programName += s->GetShaderFileId();
		}

		mShaderProgram = Assets::AssetsManager::GetInstance().LoadShaderProgram(shaders, programName);

	}
	void Material::SetTexture(const std::string& pUniformName, Assets::ITextureBase* pTexture)
	{
		if (!pTexture) return;
		
		auto it = std::find_if(mTextures.begin(), mTextures.end(), 
		[&pUniformName](const std::pair<std::string, Assets::ITextureBase*>& pair)
		{
			return pair.first == pUniformName;
		});
		
		if (it != mTextures.end())
		{
			it->second = pTexture;
		}
		else
		{
			mTextures.emplace_back(pUniformName, pTexture);
		}
	}
	
	void Material::SetProperty(const std::string& pUniformName, float pValue)
	{
		UpdateOrAddProperty(mfloatProperties, pUniformName, pValue);
	}
	void Material::SetProperty(const std::string& pUniformName, int pValue)
	{
		UpdateOrAddProperty(mIntProperties, pUniformName, pValue);
	}
	void Material::SetProperty(const std::string& pUniformName, const Vector2D& pValue)
	{
		UpdateOrAddProperty(mVec2Properties, pUniformName, pValue);
	}
	void Material::SetProperty(const std::string& pUniformName, const Vector3D& pValue)
	{
		UpdateOrAddProperty(mVec3Properties, pUniformName, pValue);
	}
	void Material::SetProperty(const std::string& pUniformName, const Vector4D& pValue)
	{
		UpdateOrAddProperty(mVec4Properties, pUniformName, pValue);
	}
	void Material::SetProperty(const std::string& pUniformName, const Matrix4DRow& pValue)
	{
		UpdateOrAddProperty(mMat4Properties, pUniformName, pValue);
	}
	void Material::RemoveProperty(const std::string& pUniformName)
	{
		std::erase_if(mTextures, [&pUniformName](const auto& pair)
		{ return pair.first == pUniformName; });
		std::erase_if(mIntProperties, [&pUniformName](const auto& pair)
		{ return pair.first == pUniformName; });
		std::erase_if(mfloatProperties, [&pUniformName](const auto& pair)
		{ return pair.first == pUniformName; });
		std::erase_if(mVec2Properties, [&pUniformName](const auto& pair)
		{ return pair.first == pUniformName; });
		std::erase_if(mVec3Properties, [&pUniformName](const auto& pair)
		{ return pair.first == pUniformName; });
		std::erase_if(mVec4Properties, [&pUniformName](const auto& pair)
		{ return pair.first == pUniformName; });
		std::erase_if(mMat4Properties, [&pUniformName](const auto& pair)
		{ return pair.first == pUniformName; });
	}
	void Material::Use(const Matrix4DRow* pTransform, const Matrix4DRow* pViewProj)
	{
		if (!mShaderProgram)
			return;

		mShaderProgram->Use();
		
		for (auto& [name, value] : mfloatProperties)
		{
			mShaderProgram->SetFloat(name.c_str(), value);
		}
		for (auto& [name, value] : mIntProperties)
		{
			mShaderProgram->SetInteger(name.c_str(), value);
		}
		for (auto& [name, value] : mVec2Properties)
		{
			mShaderProgram->SetVector2f(name.c_str(), value);
		}
		for (auto& [name, value] : mVec3Properties)
		{
			mShaderProgram->SetVector3f(name.c_str(), value);
		}
		for (auto& [name, value] : mVec4Properties)
		{
			mShaderProgram->SetVector4f(name.c_str(), value);
		}
		for (auto& [name, value] : mMat4Properties)
		{
			mShaderProgram->SetMatrix4Row(name.c_str(), value);
		}

		int slot = 0;
		for (auto& [name, tex] : mTextures)
		{
			if (tex)
			{
				tex->Bind(slot);
				++slot;
			}
		}
		if (pTransform)
		{
			mShaderProgram->SetMatrix4Row("uWorldTransform", *pTransform);
		}
		if (pViewProj)
		{
			mShaderProgram->SetMatrix4Row("uViewProj", *pViewProj);
		}
		mShaderProgram->SetFloat("uLod", 0);
	}

	void Material::Serialize(Serialization::ISerializer& pWriter) const
	{
		pWriter.BeginObject("shaders");
		if (mVertShader)
		{
			pWriter.WriteString("vertex", mVertShader->GetShaderFileId());
		}
		if (mFragShader)
		{
			pWriter.WriteString("fragment", mFragShader->GetShaderFileId());
		}
		if (mTescShader)
		{
			pWriter.WriteString("control", mTescShader->GetShaderFileId());
		}
		if (mTeseShader)
		{
			pWriter.WriteString("eval", mTeseShader->GetShaderFileId());
		}
		if (mGeomShader)
		{
			pWriter.WriteString("geometry", mGeomShader->GetShaderFileId());
		}
		pWriter.EndObject();

		if (!mTextures.empty())
		{
			pWriter.BeginArray("textures");

			for (auto& [name, tex] : mTextures)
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
		if (!mfloatProperties.empty())
		{
			pWriter.BeginArray("floatProperties");
			for (auto& [name, value] : mfloatProperties)
			{
				pWriter.BeginObject();
				pWriter.WriteString("name", name);
				pWriter.WriteFloat("value", value);
				pWriter.EndObject();
			}
			pWriter.EndArray();
		}

		// --- Int properties ---
		if (!mIntProperties.empty())
		{
			pWriter.BeginArray("intProperties");
			for (auto& [name, value] : mIntProperties)
			{
				pWriter.BeginObject();
				pWriter.WriteString("name", name);
				pWriter.WriteInt("value", value);
				pWriter.EndObject();
			}
			pWriter.EndArray();
		}

		// --- Vec2 properties ---
		if (!mVec2Properties.empty())
		{
			pWriter.BeginArray("vec2Properties");
			for (auto& [name, value] : mVec2Properties)
			{
				pWriter.BeginObject();
				pWriter.WriteString("name", name);
				pWriter.WriteVector2D("value", value);
				pWriter.EndObject();
			}
			pWriter.EndArray();
		}

		// --- Vec3 properties ---
		if (!mVec3Properties.empty())
		{
			pWriter.BeginArray("vec3Properties");
			for (auto& [name, value] : mVec3Properties)
			{
				pWriter.BeginObject();
				pWriter.WriteString("name", name);
				pWriter.WriteVector3D("value", value);
				pWriter.EndObject();
			}
			pWriter.EndArray();
		}

		// --- Vec4 properties ---
		if (!mVec4Properties.empty())
		{
			pWriter.BeginArray("vec4Properties");
			for (auto& [name, value] : mVec4Properties)
			{
				pWriter.BeginObject();
				pWriter.WriteString("name", name);
				pWriter.WriteVector4D("value", value);
				pWriter.EndObject();
			}
			pWriter.EndArray();
		}

		// --- Mat4 properties ---
		if (!mMat4Properties.empty())
		{
			pWriter.BeginArray("mat4Properties");
			for (auto& [name, value] : mMat4Properties)
			{
				pWriter.BeginObject();
				pWriter.WriteString("name", name);
				pWriter.WriteMatrice4DRow("value", value);
				pWriter.EndObject();
			}
			pWriter.EndArray();
		}
	}
	void Material::Deserialize(Serialization::IDeserializer& pReader)
	{
		if (pReader.BeginObject("shaders"))
		{
			if (auto vertex = pReader.ReadString("vertex"))
			{
				mVertShader = Assets::AssetsManager::GetInstance().LoadShader(*vertex, Render::ShaderType::VERTEX);
			}
			if (auto fragment = pReader.ReadString("fragment"))
			{
				mFragShader = Assets::AssetsManager::GetInstance().LoadShader(*fragment, Render::ShaderType::FRAGMENT);
			}
			if (auto control = pReader.ReadString("control"))
			{
				mTescShader = Assets::AssetsManager::GetInstance().LoadShader(*control, Render::ShaderType::TESSELLATION_CONTROL);
			}
			if (auto eval = pReader.ReadString("eval"))
			{
				mTeseShader = Assets::AssetsManager::GetInstance().LoadShader(*eval, Render::ShaderType::TESSELLATION_EVALUATION);
			}
			if (auto geometry = pReader.ReadString("geometry"))
			{
				mGeomShader = Assets::AssetsManager::GetInstance().LoadShader(*geometry, Render::ShaderType::GEOMETRY);
			}
			pReader.EndObject();
		}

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
							SetTexture(name, tex);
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
							SetTexture(name, tex);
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
				{
					SetProperty(*nameOpt, *valueOpt);
				}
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
				{
					SetProperty(*nameOpt, *valueOpt);
				}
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
				{
					SetProperty(*nameOpt, *valueOpt);
				}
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
				{
					SetProperty(*nameOpt, *valueOpt);
				}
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
				{
					SetProperty(*nameOpt, *valueOpt);
				}
			}
			pReader.EndObjectArray();
		}

		// --- Vec4 properties ---
		if (pReader.BeginObjectArray("mat4Properties"))
		{
			while (pReader.NextObjectElement())
			{
				auto nameOpt = pReader.ReadString("name");
				auto valueOpt = pReader.ReadMatrix4DRow("value");
				if (nameOpt && valueOpt)
				{
					SetProperty(*nameOpt, *valueOpt);
				}
			}
			pReader.EndObjectArray();
		}
		RebuildShaderProgram();
	}

	std::vector<PropertyDescriptor> Material::GetProperties()
	{
		std::vector<PropertyDescriptor> mProperties;
		mProperties.emplace_back("Vertex Shader : ", &mVertShader, PropertyType::ShaderVert);
		mProperties.emplace_back("Fragment Shader : ", &mFragShader, PropertyType::ShaderFrag);
		mProperties.emplace_back("Tesselation Control Shader : ", &mTescShader, PropertyType::ShaderTesc);
		mProperties.emplace_back("Tesselation Evaluation Shader : ", &mTeseShader, PropertyType::ShaderTese);
		mProperties.emplace_back("Geometry Shader : ", &mGeomShader, PropertyType::ShaderGeom);

		mProperties.emplace_back("Textures : ", &mTextures, PropertyType::ArrayMatTextureBase);
		mProperties.emplace_back("Ints : ", &mIntProperties, PropertyType::ArrayMatInt);
		mProperties.emplace_back("Floats : ", &mfloatProperties, PropertyType::ArrayMatFloat);
		mProperties.emplace_back("Vec2 : ", &mVec2Properties, PropertyType::ArrayMatVector2D);
		mProperties.emplace_back("Vec3 : ", &mVec3Properties, PropertyType::ArrayMatVector3D);
		mProperties.emplace_back("Vec4 : ", &mVec4Properties, PropertyType::ArrayMatVector4D);
		
		return mProperties;
	}

	std::string Material::GetFilePath() const
	{
		return Assets::AssetsManager::GetInstance().GetFileDatabase().GetPathFromID(mMaterialFileId);
	}

	void Material::SetMaterialFileId(const std::string& pFileId)
	{
		mMaterialFileId = pFileId;
	}

	void Material::Save() const
	{
		Serialization::Json::JsonWriter writer;
		Serialize(writer);
		writer.SaveDocument(Assets::AssetsManager::GetInstance().GetFileDatabase().GetPathFromID(mMaterialFileId));

		for (auto listener : mListeners)
		{
			listener->UpdateMaterial();
		}
	}

	void Material::AddMaterialListener(IBaseMaterialListener* pListener)
	{
		mListeners.push_back(pListener);
	}

	void Material::RemoveMaterialListener(IBaseMaterialListener* pListener)
	{
		std::erase(mListeners, pListener);
	}
}

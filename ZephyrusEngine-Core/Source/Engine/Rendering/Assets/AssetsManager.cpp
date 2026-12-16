#include "pch.h"
#include "AssetsManager.h"
#include <sstream>
#include "Log.h"

#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "Scene.h"
#include "ISceneContext.h"
#include "Data/MeshData.h"
#include "Interface/IMesh.h"
#include "Interface/IFont.h"
#include "Interface/ITexture2D.h"
#include "Material/IMaterial.h"
#include "ISerializationFactory.h"
#include <filesystem>

namespace Zephyrus::Assets {
	
	ITexture2D* AssetsManager::LoadTexture(const std::string& pFileId, bool pForceReload)
	{
		if (!mTextures.contains(pFileId) || pForceReload) {
			mTextures[pFileId] = loadTextureFromFile(pFileId);
			return mTextures[pFileId];
		}
		return mTextures[pFileId];
	}

	ITexture2D* AssetsManager::GetTexture(const std::string& pFileId)
	{
		if (!mTextures.contains(pFileId)) {
			std::ostringstream loadError;
			loadError << "Texture " << pFileId << " does not exists in assets manager\n";
			ZP_CORE_ERROR(loadError.str());
			return nullptr;
		}
		return mTextures[pFileId];
	}

	ICubeMapTexture* AssetsManager::LoadCubemap(const std::vector<std::string>& pCubeFileIds, const std::string& pName, bool pForceReload)
	{
		if (!mCubemaps.contains(pName) || pForceReload) {
			mCubemaps[pName] = loadCubemapFromFile(pCubeFileIds);
			return mCubemaps[pName];
		}
		return mCubemaps[pName];
	}

	ICubeMapTexture* AssetsManager::GetCubemap(const std::string& pName)
	{
		if (!mCubemaps.contains(pName)) {
			std::ostringstream loadError;
			loadError << "Cubemap " << pName << " does not exists in assets manager\n";
			ZP_CORE_ERROR(loadError.str());
			return nullptr;
		}
		return mCubemaps[pName];
	}

	AssetsManager& AssetsManager::GetInstance()
	{
		static AssetsManager instance;
		return instance;
	}

	void AssetsManager::Initialize(ISceneContext* pContext)
	{
		mContext = pContext;
		mFileDataBase.Init(mContext);
	}

	IMesh* AssetsManager::LoadMesh(const std::string& pFileId, bool pForceReload)
	{
		if (!mMeshes.contains(pFileId) || pForceReload) {
			auto data = loadMeshData(pFileId);
			mMeshes[pFileId] = mContext->GetRenderer()->LoadMeshFromData(data);
			return mMeshes[pFileId];
		}
		return mMeshes[pFileId];
	}

	IMesh* AssetsManager::GetMesh(const std::string& pFileId)
	{
		if (!mMeshes.contains(pFileId)) {
			std::ostringstream loadError;
			loadError << "Mesh " << pFileId << " does not exists in assets manager\n";
			ZP_CORE_ERROR(loadError.str());
			return nullptr;
		}
		return mMeshes[pFileId];
	}

	IFont* AssetsManager::LoadFont(const std::string& pFileId, bool pForceReload)
	{
		if (!mFonts.contains(pFileId) || pForceReload) {
			mFonts[pFileId] = loadFontFromFile(pFileId);
			return mFonts[pFileId];
		}
		return mFonts[pFileId];
	}

	IFont* AssetsManager::GetFont(const std::string& pFileId)
	{
		if (!mFonts.contains(pFileId)) {
			std::ostringstream loadError;
			loadError << "Font " << pFileId << " does not exists in assets manager\n";
			ZP_CORE_ERROR(loadError.str());
			return nullptr;
		}
		return mFonts[pFileId];
	}

	Render::IShader* AssetsManager::LoadShader(const std::string& pFileId, Render::ShaderType pShaderType, bool pForceReload)
	{
		if (!mShaders.contains(pFileId) || pForceReload) {
			mShaders[pFileId] = loadShaderFromFile(pFileId, pShaderType);
			return mShaders[pFileId];
		}
		return mShaders[pFileId];
	}

	Render::IShader* AssetsManager::GetShader(const std::string& pFileId)
	{
		if (!mShaders.contains(pFileId)) {
			std::ostringstream loadError;
			loadError << "Shader " << pFileId << " does not exists in assets manager\n";
			ZP_CORE_ERROR(loadError.str());
		}
		return mShaders[pFileId];
	}

	Render::IShaderProgram* AssetsManager::LoadShaderProgram(const std::vector<Render::IShader*>& pShaders, const std::string& pName, bool pForceReload)
	{
		if (!mShaderPrograms.contains(pName) || pForceReload) {
			mShaderPrograms[pName] = loadProgramWithShaders(pShaders);
			return mShaderPrograms[pName];
		}
		return mShaderPrograms[pName];
	}

	Material::IMaterial* AssetsManager::LoadMaterial(const std::string& pFileId, bool pForceReload)
	{
		if (!mMaterials.contains(pFileId) || pForceReload) {
			mMaterials[pFileId] = loadMaterialFromFile(pFileId);
			return mMaterials[pFileId];
		}
		return mMaterials[pFileId];
	}

	Material::IMaterial* AssetsManager::GetMaterial(const std::string& pFileId)
	{
		if (!mMaterials.contains(pFileId)) {
			std::ostringstream loadError;
			loadError << "Material " << pFileId << " does not exists in assets manager\n";
			ZP_CORE_ERROR(loadError.str());
		}
		return mMaterials[pFileId];
	}

	void AssetsManager::CleanUp()
	{
		for (auto& iter : mTextures)
		{
			if (iter.second)
			{
				delete iter.second;
				iter.second = nullptr;
			}
		}
		mTextures.clear();
		for (auto& iter : mCubemaps)
		{
			if (iter.second)
			{
				delete iter.second;
				iter.second = nullptr;
			}
		}
		mCubemaps.clear();
		for (auto& iter : mMeshes)
		{
			if (iter.second)
			{
				delete iter.second;
				iter.second = nullptr;
			}
		}
		mMeshes.clear();
		for (auto& iter : mFonts)
		{
			if (iter.second)
			{
				iter.second->Unload();
				delete iter.second;
				iter.second = nullptr;
			}
		}
		mFonts.clear();
		for (auto& iter : mShaders)
		{
			iter.second->Unload();
			delete iter.second;
			iter.second = nullptr;
		}
		mShaders.clear();
		for (auto& iter : mShaderPrograms)
		{
			iter.second->Unload();
			delete iter.second;
			iter.second = nullptr;
		}
		mShaderPrograms.clear();
		for (auto& iter : mMaterials)
		{
			delete iter.second;
			iter.second = nullptr;
		}
		mMaterials.clear();
	}

	ITexture2D* AssetsManager::loadTextureFromFile(const std::string& pFileId)
	{
		return mContext->GetRenderer()->LoadTexture(mFileDataBase.GetPathFromID(pFileId), pFileId);
	}

	MeshData AssetsManager::loadMeshData(const std::string& pFileId)
	{
		std::string path =mFileDataBase.GetPathFromID(pFileId);
		MeshData data;
		data.SourceFileId = pFileId;

		std::string extension = std::filesystem::path(path).extension().string();
		std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);

		if (extension == ".obj")
		{
			tinyobj::attrib_t attributes;
			std::vector<tinyobj::shape_t> shapes;
			std::vector<tinyobj::material_t> materials;
			std::string warning, errors;

			bool success = tinyobj::LoadObj(&attributes, &shapes, &materials, &warning, &errors, path.c_str());
			if (!success)
			{
				ZP_CORE_ERROR("Mesh " + path + " does not exist or is not .obj");
				return data;
			}

			std::vector<Render::Vertex> vertices;
			std::vector<uint32_t> indices;
			for (auto& shape : shapes)
			{
				auto& mesh = shape.mesh;
				for (auto& index : mesh.indices)
				{
					Vector3D position = {
						attributes.vertices[index.vertex_index * 3],
						attributes.vertices[index.vertex_index * 3 + 1],
						attributes.vertices[index.vertex_index * 3 + 2]
					};
					Vector3D normal = {
						attributes.normals[index.normal_index * 3],
						attributes.normals[index.normal_index * 3 + 1],
						attributes.normals[index.normal_index * 3 + 2]
					};
					Vector2D texCoord = {
						attributes.texcoords[index.texcoord_index * 2],
						attributes.texcoords[index.texcoord_index * 2 + 1]
					};
					vertices.push_back({ position, normal, texCoord });
					indices.push_back(static_cast<uint32_t>(indices.size()));
				}
			}

			data.Vertices = std::move(vertices);
			data.Indices = std::move(indices);
			ZP_LOAD("Mesh " + path + " successfully loaded");
		}
		else if (extension == ".fbx")
		{
			ZP_CORE_WARN("FBX loading not implemented yet.");
		}
		else
		{
			ZP_CORE_ERROR("Unsupported mesh format: " + extension);
		}

		return data;
	}

	IFont* AssetsManager::loadFontFromFile(const std::string& pFileId)
	{
		return mContext->GetRenderer()->LoadFont(mFileDataBase.GetPathFromID(pFileId), pFileId);
	}

	Render::IShader* AssetsManager::loadShaderFromFile(const std::string& pFileId, ShaderType pShaderType)
	{
		return mContext->GetRenderer()->LoadShader(mFileDataBase.GetPathFromID(pFileId), pFileId, pShaderType);
	}

	Render::IShaderProgram* AssetsManager::loadProgramWithShaders(const std::vector<Render::IShader*>& pShaders) const
	{
		return mContext->GetRenderer()->LoadShaderProgram(pShaders);
	}

	ICubeMapTexture* AssetsManager::loadCubemapFromFile(const std::vector<std::string>& pCubeFileIds) const
	{		
		return mContext->GetRenderer()->LoadCubemap(pCubeFileIds);
	}

	Material::IMaterial* AssetsManager::loadMaterialFromFile(const std::string& pMaterialFileId)
	{
		auto mat = mContext->GetRenderer()->CreateMaterial();
		mat->SetMaterialFileId(pMaterialFileId);
		std::string filePath = mFileDataBase.GetPathFromID(pMaterialFileId);
		auto reader = mContext->GetSerializationFactory()->CreateDeserializer();
		if (reader->LoadDocument(filePath))
		{
			mat->Deserialize(*reader);
		}
		else
		{
			return nullptr;
		}
		return mat;
	}
}

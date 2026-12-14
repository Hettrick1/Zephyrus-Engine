#pragma once

#include "../Interface/IShaderProgram.h"
#include "../Interface/IShader.h"
#include "FileSystem/AssetDataBase.h"
#include "Vertex.h"

#include <map>
#include <string>
#include <string_view>


class ISceneContext;

namespace Zephyrus::Material
{
	class IMaterial;
}

namespace Zephyrus::Assets 
{

	class IMesh;
	struct MeshData;
	class ITexture2D;
	class IFont;
	class ICubeMapTexture;

	/// Defines the types of an asset.
	enum class AssetType
	{
		Mesh,
		Texture,
		Font,
		Shader
	};

	/// Represents the singleton that loads, stores, and retrieves the assets.
	class AssetsManager
	{
	private:
		std::map<std::string, ITexture2D*> mTextures = {};
		std::map<std::string, IMesh*> mMeshes = {};
		std::map<std::string, IFont*> mFonts = {};
		std::map<std::string, Render::IShader*> mShaders = {};
		std::map<std::string, Render::IShaderProgram*> mShaderPrograms = {};
		std::map<std::string, ICubeMapTexture*> mCubemaps = {};
		std::map<std::string, Material::IMaterial*> mMaterials = {};
		ISceneContext* mContext = { nullptr };

		AssetDataBase mFileDataBase;
	private:
		/// Constructs the assets manager.
		AssetsManager() = default;

		/// Loads a texture from a file.
		ITexture2D* loadTextureFromFile(const std::string& pFileId);
		/// Loads the data of a mesh from a file.
		MeshData loadMeshData(const std::string& pFileId);
		/// Loads a font from a file.
		IFont* loadFontFromFile(const std::string& pFileId);
		/// Loads a shader from a file.
		Render::IShader* loadShaderFromFile(const std::string& pFileId, Render::ShaderType pShaderType);
		/// Creates a shader program from a list of shaders.
		Render::IShaderProgram* loadProgramWithShaders(const std::vector<Render::IShader*>& pShaders) const;
		/// Loads a cube map from a list of face IDs.
		ICubeMapTexture* loadCubemapFromFile(const std::vector<std::string>& pCubeFileIds) const;
		/// Loads a material from a file.
		Material::IMaterial* loadMaterialFromFile(const std::string& pMaterialFileId);

	public:
		AssetsManager(AssetsManager const&) = delete;
		void operator=(AssetsManager const&) = delete;

		/// Returns the instance of the assets manager.
		static AssetsManager& GetInstance();

		// TODO : Remove this, with ids we won't need them anymore
		const std::string IMPORT_PATH = "../Content/";
		const std::string MESH_PATH = "../Content/Meshes/";
		const std::string FONT_PATH = "../Content/Fonts/";
		const std::string SHADER_PATH = "../Content/Shaders/";

		/// Sets the context and initializes the asset database.
		void Initialize(ISceneContext* pContext);

		/// Loads a texture and stores it by its ID.
		ITexture2D* LoadTexture(const std::string& pFileId, bool pForceReload = false);
		/// Returns the loaded texture that matches an ID.
		ITexture2D* GetTexture(const std::string& pFileId);

		/// Loads a cube map and stores it by its name.
		ICubeMapTexture* LoadCubemap(const std::vector<std::string>& pCubeFileIds, const std::string& pName, bool pForceReload = false);
		/// Returns the loaded cube map that matches a name.
		ICubeMapTexture* GetCubemap(const std::string& pName);

		/// Loads a mesh and stores it by its ID.
		IMesh* LoadMesh(const std::string& pFileId, bool pForceReload = false);
		/// Returns the loaded mesh that matches an ID.
		IMesh* GetMesh(const std::string& pFileId);

		/// Loads a font and stores it by its ID.
		IFont* LoadFont(const std::string& pFileId, bool pForceReload = false);
		/// Returns the loaded font that matches an ID.
		IFont* GetFont(const std::string& pFileId);

		/// Loads a shader and stores it by its ID.
		Render::IShader* LoadShader(const std::string& pFileId, Render::ShaderType pType, bool pForceReload = false);
		/// Returns the loaded shader that matches an ID.
		Render::IShader* GetShader(const std::string& pFileId);
		/// Creates a shader program from a list of shaders and stores it by its name.
		Render::IShaderProgram* LoadShaderProgram(const std::vector<Render::IShader*>& pShaders, const std::string& pName, bool pForceReload = false);

		/// Loads a material and stores it by its ID.
		Material::IMaterial* LoadMaterial(const std::string& pFileId, bool pForceReload = false);
		/// Returns the loaded material that matches an ID.
		Material::IMaterial* GetMaterial(const std::string& pFileId);

		/// Returns the asset database.
		AssetDataBase& GetFileDatabase() { return mFileDataBase; }

		/// Clears all the loaded assets.
		void CleanUp();
	};
}

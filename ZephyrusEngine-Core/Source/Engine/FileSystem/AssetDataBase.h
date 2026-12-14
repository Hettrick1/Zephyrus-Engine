#pragma once

#include <filesystem>
#include <unordered_map>
#include <string>
#include <vector>

namespace Zephyrus
{
    class ISceneContext;

    /// Represents the database of the project assets.
    class AssetDataBase
    {
    private:
        const std::filesystem::path mContentFilePath = "../Content";
        /// The asset paths indexed by their ID.
        std::unordered_map<std::string, std::string> mContent;
        //std::vector<std::filesystem::path> mMetaFiles;
        std::vector<std::filesystem::path> mFiles;
        ISceneContext* mContext{ nullptr };

        /// The asset IDs indexed by their path. You should not use this.
        std::unordered_map<std::string, std::string> mContentTEMP;
    public:
        /// Initializes the asset database.
        void Init(ISceneContext* pContext);
        /// Scans the content folder again.
        void RefreshContent();
        /// Reads the metadata of a file, or creates it if it does not exist.
        void RetriveMetaDatas(std::filesystem::path pFile);
        /// Scans a folder and its subfolders for asset files.
        void CheckForFiles(const std::filesystem::path& pFilePath);
        /// Returns the path of an asset from its ID.
        /// @return The path, or "None" if the ID is unknown.
        std::string GetPathFromID(const std::string& pAssetId);
        /// Updates the path of an asset from its ID.
        void UpdatePathFromID(const std::string& pAssetId, const std::string& pPath);
        /// Creates the metadata of a file.
        /// @return The ID of the new asset.
        std::string CreateMetaFromFile(const std::filesystem::path& pFilePath);

        /// Returns the asset paths indexed by their ID.
        const std::unordered_map<std::string, std::string>& GetContent() { return mContent; }

        // TEMP
        /// Returns the ID of an asset from its path.
        /// @return The ID, or the given path if it is unknown. You should not use this, only here for debug purposes.
        std::string GetIdFromPath(const std::string& pPath);
    };
}
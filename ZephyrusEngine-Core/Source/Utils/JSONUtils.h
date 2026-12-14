#pragma once
#include <optional>
#include "Vector3D.h"
#include "Vector2D.h"
#include "rapidjson/document.h"
#include <rapidjson/stringbuffer.h>
#include <rapidjson/prettywriter.h>
#include "ISerializer.h"
#include "IDeserializer.h"
#include <stack>
#include <fstream>
#include <string>
#include <vector>
#include "Log.h"

namespace Serialization::Json
{
	/// Represents a deserializer that reads a JSON file.
	class JsonReader : public IDeserializer
	{
	private:
		rapidjson::Document mDocument;
		const rapidjson::Value* mCurrentValue{ nullptr };
		const rapidjson::Value* mSavedCurrentValue{ nullptr };
		std::stack<const rapidjson::Value*> mContextStack;

		/// Represents the state of an array being read.
		struct ArrayContext
		{
			const rapidjson::Value* arr = nullptr;
			rapidjson::Value::ConstValueIterator it;
			rapidjson::Value::ConstValueIterator end;
		};
		std::stack<ArrayContext> mArrayStack;

		/// Returns a member of a JSON value.
		const rapidjson::Value* GetMember(const rapidjson::Value* parent, const char* key);

	public:
		int stackCount = 0;

		bool LoadDocument(const std::string& pFilepath) override;
		bool BeginObject(const char* pKey = nullptr) override;
		void EndObject() override;

		std::optional<std::string> ReadString(const char* pKey = nullptr) override;
		std::optional<float> ReadFloat(const char* pKey = nullptr) override;
		std::optional<int> ReadInt(const char* pKey = nullptr) override;
		std::optional<bool> ReadBool(const char* pKey = nullptr) override;
		std::optional<Vector4D> ReadVector4D(const char* pKey = nullptr) override;
		std::optional<Vector3D> ReadVector3D(const char* pKey = nullptr) override;
		std::optional<Vector2D> ReadVector2D(const char* pKey = nullptr) override;
		std::optional<Matrix4DRow> ReadMatrix4DRow(const char* pKey = nullptr) override;

		template<typename T>
		/// Reads an array of values of a given type.
		std::optional<std::vector<T>> ReadArray(const char* pKey = nullptr)
		{
			const auto* arr = pKey ? GetMember(mCurrentValue, pKey) : mCurrentValue;
			if (!arr || !arr->IsArray())
			{
				return std::nullopt;
			}

			std::vector<T> result;
			for (auto& val : arr->GetArray())
			{
				if constexpr (std::is_same_v<T, std::string>)
				{
					if (val.IsString()) result.push_back(val.GetString());
				}
				else if constexpr (std::is_same_v<T, float>)
				{
					if (val.IsNumber()) result.push_back(val.GetFloat());
				}
				else if constexpr (std::is_same_v<T, int>)
				{
					if (val.IsInt()) result.push_back(val.GetInt());
				}
				else if constexpr (std::is_same_v<T, bool>)
				{
					if (val.IsBool()) result.push_back(val.GetBool());
				}
				else
				{
					ZP_CORE_ERROR("Type not supported for ReadArray");
				}
			}
			return result;
		}

		std::optional<std::vector<std::string>> ReadArrayString(const char* pKey = nullptr) override;
		std::optional<std::vector<float>> ReadArrayFloat(const char* pKey = nullptr) override;
		std::optional<std::vector<int>> ReadArrayInt(const char* pKey = nullptr) override;
		std::optional<std::vector<bool>> ReadArrayBool(const char* pKey = nullptr) override;
		std::optional<std::vector<Vector4D>> ReadArrayVector4D(const char* pKey = nullptr) override;
		std::optional<std::vector<Vector3D>> ReadArrayVector3D(const char* pKey = nullptr) override;
		std::optional<std::vector<Vector2D>> ReadArrayVector2D(const char* pKey = nullptr) override;

		bool BeginObjectArray(const char* pKey) override;
		bool NextObjectElement() override;
		void EndObjectArray() override;

		int GetStackCount() const override { return stackCount; }
	};

	/// Represents a serializer that writes a JSON file.
	class JsonWriter : public ISerializer
	{
	private:
		rapidjson::Document mDocument;
		rapidjson::Document::AllocatorType* mAllocator;
		rapidjson::Value* mCurrentValue;
		std::stack<rapidjson::Value*> mParentStack;
	public:
		/// Constructs a JSON writer.
		JsonWriter();
		void BeginObject(const char* pKey = nullptr) override;
		void EndObject() override;
		void BeginArray(const char* pKey) override;
		void EndArray() override;
		void WriteString(const char* pKey, const std::string& pValue) override;
		void WriteFloat(const char* pKey, float pValue) override;
		void WriteInt(const char* pKey, int pValue) override;
		void WriteBool(const char* pKey, bool pValue) override;
		void WriteVector4D(const char* pKey, const Vector4D& pVec) override;
		void WriteVector3D(const char* pKey, const Vector3D& pVec) override;
		void WriteVector2D(const char* pKey, const Vector2D& pVec) override;
		void WriteMatrice4DRow(const char* pKey, const Matrix4DRow& pMat) override;
		void PushString(const std::string& pValue) override;
		void PushFloat(float pValue) override;
		void PushInt(int pValue) override;
		void PushBool(bool pValue) override;
		bool SaveDocument(const std::string& pFilepath) override;
		/// Returns the JSON document.
		const rapidjson::Document& GetDoc()
		{
			return mDocument;
		}
	};

}

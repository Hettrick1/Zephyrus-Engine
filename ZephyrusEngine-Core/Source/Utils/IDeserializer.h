#pragma once

#include <string>
#include <optional>
#include <vector>
#include "Vector2D.h"
#include "Vector3D.h"
#include "Vector4D.h"
#include "Matrix4DRow.h"

namespace Serialization
{
	/// Represents a reader of serialized data.
	/// The read methods use the current value when the key is nullptr, and return an empty optional when the value is missing.
	class IDeserializer
	{
	public:
		/// Destructs the deserializer.
		virtual ~IDeserializer() = default;

		/// Loads a document from a file.
		virtual bool LoadDocument(const std::string& pFilepath) = 0;
		/// Enters an object.
		virtual bool BeginObject(const char* pKey = nullptr) = 0;
		/// Leaves the current object.
		virtual void EndObject() = 0;

		virtual int GetStackCount() const = 0;

		/// Reads a string.
		virtual std::optional<std::string> ReadString(const char* pKey = nullptr) = 0;
		/// Reads a float.
		virtual std::optional<float> ReadFloat(const char* pKey = nullptr) = 0;
		/// Reads an integer.
		virtual std::optional<int> ReadInt(const char* pKey = nullptr) = 0;
		/// Reads a boolean.
		virtual std::optional<bool> ReadBool(const char* pKey = nullptr) = 0;
		/// Reads a vec4.
		virtual std::optional<Vector4D> ReadVector4D(const char* pKey = nullptr) = 0;
		/// Reads a vec3.
		virtual std::optional<Vector3D> ReadVector3D(const char* pKey = nullptr) = 0;
		/// Reads a vec2.
		virtual std::optional<Vector2D> ReadVector2D(const char* pKey = nullptr) = 0;
		/// Reads a mat4.
		virtual std::optional<Matrix4DRow> ReadMatrix4DRow(const char* pKey = nullptr) = 0;

		/// Reads an array of strings.
		virtual std::optional<std::vector<std::string>> ReadArrayString(const char* pKey = nullptr) = 0;
		/// Reads an array of floats.
		virtual std::optional<std::vector<float>> ReadArrayFloat(const char* pKey = nullptr) = 0;
		/// Reads an array of integers.
		virtual std::optional<std::vector<int>> ReadArrayInt(const char* pKey = nullptr) = 0;
		/// Reads an array of booleans.
		virtual std::optional<std::vector<bool>> ReadArrayBool(const char* pKey = nullptr) = 0;
		/// Reads an array of vec4s.
		virtual std::optional<std::vector<Vector4D>> ReadArrayVector4D(const char* pKey = nullptr) = 0;
		/// Reads an array of vec3s.
		virtual std::optional<std::vector<Vector3D>> ReadArrayVector3D(const char* pKey = nullptr) = 0;
		/// Reads an array of vec2s.
		virtual std::optional<std::vector<Vector2D>> ReadArrayVector2D(const char* pKey = nullptr) = 0;

		/// Enters an array of objects.
		virtual bool BeginObjectArray(const char* pKey) = 0;
		/// Moves to the next object of the array.
		virtual bool NextObjectElement() = 0;
		/// Leaves the array of objects.
		virtual void EndObjectArray() = 0;
	};

}
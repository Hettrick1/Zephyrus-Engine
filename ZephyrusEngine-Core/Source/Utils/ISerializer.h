#pragma once
#include <string>
#include "Vector3D.h"
#include "Vector2D.h"
#include "Vector4D.h"
#include "Matrix4DRow.h"

namespace Serialization
{
	/// Represents a writer of serialized data.
	class ISerializer
	{
	public:
		/// Destructs the serializer.
		virtual ~ISerializer() = default;

		/// Begins an object.
		virtual void BeginObject(const char* pKey = nullptr) = 0;
		/// Ends the current object.
		virtual void EndObject() = 0;
		/// Begins an array.
		virtual void BeginArray(const char* pKey) = 0;
		/// Ends the current array.
		virtual void EndArray() = 0;
		/// Writes a string.
		virtual void WriteString(const char* pKey, const std::string& pValue) = 0;
		/// Writes a float.
		virtual void WriteFloat(const char* pKey, float pValue) = 0;
		/// Writes an integer.
		virtual void WriteInt(const char* pKey, int pValue) = 0;
		/// Writes a boolean.
		virtual void WriteBool(const char* pKey, bool pValue) = 0;
		/// Writes a vec4.
		virtual void WriteVector4D(const char* pKey, const Vector4D& pVec) = 0;
		/// Writes a vec3.
		virtual void WriteVector3D(const char* pKey, const Vector3D& pVec) = 0;
		/// Writes a vec2.
		virtual void WriteVector2D(const char* pKey, const Vector2D& pVec) = 0;
		/// Writes a mat4.
		virtual void WriteMatrice4DRow(const char* pKey, const Matrix4DRow& pMat) = 0;
		/// Pushes a string to the current array.
		virtual void PushString(const std::string& pValue) = 0;
		/// Pushes a float to the current array.
		virtual void PushFloat(float pValue) = 0;
		/// Pushes an integer to the current array.
		virtual void PushInt(int pValue) = 0;
		/// Pushes a boolean to the current array.
		virtual void PushBool(bool pValue) = 0;
		/// Saves the document to a file.
		virtual bool SaveDocument(const std::string& pFilepath) = 0;
	};

}
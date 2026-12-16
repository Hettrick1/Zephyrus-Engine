#pragma once

#include "Vector3D.h"
#include "Matrix4DRow.h"
#include "Physics/HitResult.h"

using Zephyrus::Physics::HitResult;

namespace Zephyrus::Debug
{
	/// The line vertices of a unit box, two per edge.
	constexpr float BoxVertices[] = 
	{
		-0.5f, -0.5f, -0.5f,   0.5f, -0.5f, -0.5f,
		 0.5f, -0.5f, -0.5f,   0.5f,  0.5f, -0.5f,
		 0.5f,  0.5f, -0.5f,  -0.5f,  0.5f, -0.5f,
		-0.5f,  0.5f, -0.5f,  -0.5f, -0.5f, -0.5f,

		-0.5f, -0.5f,  0.5f,   0.5f, -0.5f,  0.5f,
		 0.5f, -0.5f,  0.5f,   0.5f,  0.5f,  0.5f,
		 0.5f,  0.5f,  0.5f,  -0.5f,  0.5f,  0.5f,
		-0.5f,  0.5f,  0.5f,  -0.5f, -0.5f,  0.5f,

		-0.5f, -0.5f, -0.5f,  -0.5f, -0.5f,  0.5f,
		 0.5f, -0.5f, -0.5f,   0.5f, -0.5f,  0.5f,
		 0.5f,  0.5f, -0.5f,   0.5f,  0.5f,  0.5f,
		-0.5f,  0.5f, -0.5f,  -0.5f,  0.5f,  0.5f
	};

	/// Represents a debug line.
	struct DebugLine
	{
		/// Constructs a debug line.
		DebugLine(Vector3D pStart, Vector3D pEnd, const HitResult& pHit = {}, const Vector3D& pColor = Vector3D::unitX)
			: Start(pStart), End(pEnd), Hit(pHit), Color(pColor)
		{
		}

		friend auto operator<=>(const DebugLine& a, const DebugLine& b) = default;

		Vector3D Start;
		Vector3D End;
		Vector3D Color;
		HitResult Hit;
	};

	/// Represents a debug box.
	struct DebugBox
	{
		/// Constructs a debug box.
		DebugBox(Vector3D pPosition, Vector3D pExtents, const HitResult& pHit = {}, const Vector3D& pColor = Vector3D::unitY)
			: Position(pPosition), Extents(pExtents), Hit(pHit), Color(pColor)
		{
			for (int i = 0; i < 72; i += 3)
			{
				Vertices.push_back((Extents.x * 2 * BoxVertices[i]) + Position.x);
				Vertices.push_back((Extents.y * 2 * BoxVertices[i + 1]) + Position.y);
				Vertices.push_back((Extents.z * 2 * BoxVertices[i + 2]) + Position.z);
				Vertices.push_back(Color.x);
				Vertices.push_back(Color.y);
				Vertices.push_back(Color.z);
			}
		}

		friend auto operator<=>(const DebugBox& a, const DebugBox& b) = default;

		/// Returns a copy of the box vertices.
		std::vector<float> GetBoxVertices() const
		{
			return Vertices;
		}

		/// The positions and colors of the vertices, interleaved.
		std::vector<float> Vertices;
		Vector3D Position;
		/// The half size of the box on each axis.
		Vector3D Extents;
		Vector3D Color;
		HitResult Hit;
	};

	/// Represents a persistent debug box.
	struct PersistentDebugBox
	{
		/// Constructs a persistent debug box.
		PersistentDebugBox(const Matrix4DRow& pMatrix, const Vector3D& pColor = Vector3D::unitY, unsigned pLineWidth = 1)
			: WorldTransform(pMatrix), Color(pColor), LineWidth(pLineWidth)
		{
		}

		friend auto operator<=>(const PersistentDebugBox& a, const PersistentDebugBox& b) = default;

		Matrix4DRow WorldTransform;
		Vector3D Color;
		unsigned LineWidth;
	};

	/// Represents a debug arrow.
	struct Debug2DArrow
	{
		/// Constructs a debug arrow.
		Debug2DArrow(Vector3D pStart, Vector3D pEnd, const Vector3D& pColor = Vector3D::unitX, float pArrowSize = 2.0f)
			: Start(pStart), End(pEnd), Color(pColor), ArrowSize(pArrowSize)
		{
			LineVertices.push_back(Start.x);
			LineVertices.push_back(Start.y);
			LineVertices.push_back(Start.z);

			LineVertices.push_back(Color.x);
			LineVertices.push_back(Color.y);
			LineVertices.push_back(Color.z);

			LineVertices.push_back(End.x);
			LineVertices.push_back(End.y);
			LineVertices.push_back(End.z);

			LineVertices.push_back(Color.x);
			LineVertices.push_back(Color.y);
			LineVertices.push_back(Color.z);

			Vector3D dir = Vector3D::Normalize(Start - End);
			Vector3D tempUp = Vector3D(0.0f, 0.0f, 1.0f);
			if (zpMaths::Abs(Vector3D::Dot(dir, tempUp)) > 0.99f) {
				tempUp = Vector3D(0.0f, 1.0f, 0.0f);
			}

			Vector3D right = Vector3D::Normalize(Vector3D::Cross(dir, tempUp));
			Vector3D up = Vector3D::Normalize(Vector3D::Cross(right, dir));

			Vector3D arrowBase = End + (dir * 0.25f * ArrowSize) + (dir * 0.1f);

			Vector3D v1 = arrowBase + (right * 0.125f * ArrowSize);
			Vector3D v2 = arrowBase - (right * 0.125f * ArrowSize);

			TriangleVertices.push_back(End.x + (dir.x * 0.1f));
			TriangleVertices.push_back(End.y + (dir.y * 0.1f));
			TriangleVertices.push_back(End.z + (dir.z * 0.1f));

			TriangleVertices.push_back(Color.x);
			TriangleVertices.push_back(Color.y);
			TriangleVertices.push_back(Color.z);

			TriangleVertices.push_back(v1.x);
			TriangleVertices.push_back(v1.y);
			TriangleVertices.push_back(v1.z);

			TriangleVertices.push_back(Color.x);
			TriangleVertices.push_back(Color.y);
			TriangleVertices.push_back(Color.z);

			TriangleVertices.push_back(v2.x);
			TriangleVertices.push_back(v2.y);
			TriangleVertices.push_back(v2.z);

			TriangleVertices.push_back(Color.x);
			TriangleVertices.push_back(Color.y);
			TriangleVertices.push_back(Color.z);
		}

		friend auto operator<=>(const Debug2DArrow& a, const Debug2DArrow& b) = default;

		/// The positions and colors of the line vertices, interleaved.
		std::vector<float> LineVertices;
		/// The positions and colors of the arrowhead vertices, interleaved.
		std::vector<float> TriangleVertices;

		Vector3D Start;
		Vector3D End;
		Vector3D Color;

		float ArrowSize;

		/// Returns a copy of the line vertices.
		std::vector<float> GetLineVertices() const
		{
			return LineVertices;
		}

		/// Returns a copy of the arrowhead vertices.
		std::vector<float> GetTriangleVertices() const
		{
			return TriangleVertices;
		}
	};

}
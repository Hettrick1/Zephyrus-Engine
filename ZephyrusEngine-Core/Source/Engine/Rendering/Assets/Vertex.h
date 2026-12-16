#pragma once

#include "Vector2D.h"
#include "Vector3D.h"

namespace Zephyrus::Render 
{
	/// Represents a vertex of a mesh.
	struct Vertex
	{
		Vector3D Position;
		Vector3D Normal;
		Vector2D TexCoord;
	};
}
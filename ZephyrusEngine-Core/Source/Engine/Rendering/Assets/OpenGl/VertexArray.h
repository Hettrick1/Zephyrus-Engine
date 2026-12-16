#pragma once
namespace Zephyrus::Assets 
{
	/// The vertices of a sprite, with a position, a normal, and texture coordinates.
	constexpr float SpriteVertices[] = 
	{
		//POSITION                      NORMALS                     TEXCOORDS
		-0.5f, 0.5f, 0.0f,              0.0f, 0.0f, 0.0f,           0.0f, 0.0f,     //top left
		0.5f, 0.5f, 0.0f,               0.0f, 0.0f, 0.0f,           1.0f, 0.0f,     //top right
		-0.5f, -0.5f, 0.0f,             0.0f, 0.0f, 0.0f,           0.0f, 1.0f,     //bottom left
		0.5f, -0.5f, 0.0f,              0.0f, 0.0f, 0.0f,           1.0f, 1.0f,     //bottom right
	};

	/// The vertices of a fullscreen quad, with a position, a normal, and texture coordinates.
	constexpr float FullscreenQuadVertices[] = 
	{
		// POSITION          NORMALS         TEXCOORDS
		-1.0f,  1.0f, 0.0f,  0.0f,0.0f,0.0f,  0.0f, 1.0f, // top-left
		 1.0f,  1.0f, 0.0f,  0.0f,0.0f,0.0f,  1.0f, 1.0f, // top-right
		-1.0f, -1.0f, 0.0f,  0.0f,0.0f,0.0f,  0.0f, 0.0f, // bottom-left
		 1.0f, -1.0f, 0.0f,  0.0f,0.0f,0.0f,  1.0f, 0.0f  // bottom-right
	};

	/// Represents an OpenGL vertex array and its vertex buffer.
	class VertexArrayOpenGL
	{
	private:
		unsigned int mVertexCount{ 0u };

		unsigned int mVertexArrayId{ 0u };
		unsigned int mVertexBufferId{ 0u };

	public:
		/// Constructs a vertex array from vertices.
		VertexArrayOpenGL(const float* pVertices, unsigned int pVerticeCount);
		/// Destructs the vertex array.
		~VertexArrayOpenGL();

		VertexArrayOpenGL(const VertexArrayOpenGL&) = delete;
		VertexArrayOpenGL& operator=(const VertexArrayOpenGL& other) = delete;

		/// Activates the vertex array.
		void SetActive();

		/// Returns the number of vertices.
		unsigned int GetVerticeCount() const
		{
			return mVertexCount;
		}
	};
}
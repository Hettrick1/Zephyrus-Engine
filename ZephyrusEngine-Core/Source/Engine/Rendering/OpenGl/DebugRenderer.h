#pragma once

#include "IRenderer.h"
#include "VertexArray.h"
#include "Interface/IShaderProgram.h"
#include "Window.h"
#include "Matrix4DRow.h"
#include "DebugLine.h"

namespace Zephyrus::Render 
{
	/// Represents the renderer of the debug visualizations.
	class DebugRenderer
	{
	private:
		struct Impl;
		std::unique_ptr<Impl> mImpl;

	public:
		/// Constructs the debug renderer.
		DebugRenderer();
		/// Destructs the debug renderer.
		~DebugRenderer();

		/// Initializes the debug renderer with a window.
		void Initialize(const Window& pWindow);
		/// Releases all the resources used by the debug renderer.
		void Unload();

		/// Draws the debug elements.
		void Draw(IRenderer& pRenderer);

		/// Adds a debug line.
		void AddDebugLine(const Zephyrus::Debug::DebugLine& pLine, int index = -1);
		/// Adds a debug box from a world transform.
		void AddDebugBox(const Matrix4DRow& pWorldTransform);
		/// Adds a debug box.
		void AddDebugBox(const Zephyrus::Debug::DebugBox& pBox, int index = -1);
		/// Adds a debug arrow.
		void AddDebugArrow(const Zephyrus::Debug::Debug2DArrow& pBox, int index = -1);

		/// Adds a persistent debug box.
		void AddPersistantDebugBox(const Zephyrus::Debug::PersistentDebugBox& pBox);
		/// Removes a persistent debug box.
		void RemovePersistantDebugBox(const Zephyrus::Debug::PersistentDebugBox& pBox);

		/// Draws the box of the selected actor.
		void DrawSelectedBox(const Matrix4DRow& pWorldTransform);

		/// Sets the view matrix.
		void SetViewMatrix(const Matrix4DRow& pViewMatrix);
		/// Sets the projection matrix.
		void SetProjMatrix(const Matrix4DRow& pProjMatrix);

		/// Flushes all the debug elements.
		void FlushDebugElements();
		/// Flushes the debug lines.
		void FlushDebugLines(int index = -1);
		/// Flushes the debug boxes.
		void FlushDebugBoxes(int index = -1);
		/// Flushes the debug arrows.
		void FlushDebugArrows(int index = -1);

		/// Enables or disables the debug drawing.
		void SetDrawDebug(bool pDraw);
		/// Enables or disables the drawing of the lines.
		void SetDrawLines(bool pDraw);
		/// Enables or disables the drawing of the boxes.
		void SetDrawBoxes(bool pDraw);
		/// Enables or disables the drawing of the selected box.
		void SetDrawSelected(bool pDraw);
	};
}
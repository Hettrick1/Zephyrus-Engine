#pragma once
#include <glew.h>
#include <GLFW/glfw3.h>
#include "Vector2D.h"
#include "Log.h"

namespace Zephyrus::Application 
{
	/// Represents a GLFW window and its dimensions.
	class Window
	{
	private:
		GLFWwindow* mGlfwWindow{ nullptr };
		Vector2D mDimensions;
		bool mResizable = { false };
		bool mFullscreen = { false };

	public:
		/// Constructs a window.
		Window(int pWidth = 800, int pHeight = 700, bool pIsResizable = false, bool pFullscreen = false);
		Window(const Window&) = delete;
		void operator = (const Window&) = delete;

		/// Returns the current window dimensions.
		Vector2D GetDimensions() const;
		/// Sets the window dimensions.
		void SetDimensions(const Vector2D& pDimensions);

		/// Returns the underlying GLFW window.
		GLFWwindow* GetGlfwWindow() const;

		/// Opens the window.
		bool Open(const std::string& pTitle);
		/// Closes and destroys the window.
		void Close();
	};

}
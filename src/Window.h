#pragma once

#include <string>
#include <vector>
#include <glm/glm.hpp>

struct GLFWwindow;
struct GLFWmonitor;
struct GLFWvidmode;

using glm::vec2;
using glm::ivec2;
namespace Engine {
	class Window {
		GLFWwindow* window_{};
		GLFWmonitor* monitor_{};
		const GLFWvidmode* mode_{};
		std::string title_;
		int width_;
		int height_;
		vec2 cursorPos_{};
		vec2 cursorOffset_{};
		std::vector< bool > keys;
		int swapInterval_{ 1 };
		bool isFullscreen_{ 0 };
		bool isFirstFrame_{ 1 };
		ivec2 windowSize_{};
		ivec2 windowPos_{};
		int polygonMode_[ 2 ];
		void init_();
		void initMonitor_();
		void toggleVsync_();
		void toggleFullscreen_();
		void togglePolygonMode_();
		void toggleCursor_();
		static void framebuffer_size_callback_( GLFWwindow* window, int width, int height );
		static void key_callback_( GLFWwindow* window, int key, int scancode, int action, int mods );
		static void mouse_callback_( GLFWwindow* window, double xpos, double ypos );
		static void createWindowHints_();
		static void platformDebug_();

	public:
		[[nodiscard]] Window( const char* title, int width, int height );
		[[nodiscard]] GLFWwindow* get() const;
		[[nodiscard]] bool shouldClose() const;
		void swapBuffers() const;
		void resetKey( int key );
		bool isKeyPressed( int key );
		static void pollEvents();
		static void clear();
		void rename( std::string title );
		float getAspectRatio() const;
		int getWidth() const;
		int getHeight() const;
		vec2 getCursorOffset();
		char lastKey{};

		~Window();
		Window( const Window& ) = delete;
		Window &operator=( const Window& ) = delete;
	};
}

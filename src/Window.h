#pragma once

#include <string>
#include <vector>

struct GLFWwindow;
struct GLFWmonitor;
struct GLFWvidmode;

namespace Engine {
    class Window {
        GLFWwindow* window_{};
		GLFWmonitor* monitor_{};
		const GLFWvidmode* mode_{};
        std::string title_;
        int width_;
        int height_;
		std::vector< bool > keys;
		bool swapInterval_{ 1 };
		bool isFullscreen_{ 0 };
		int polygonMode_[ 2 ];
        void init_();
		void initMonitor_();
		void toggleVsync_();
		void toggleFullscreen_();
		void togglePolygonMode_();
        static void framebuffer_size_callback_( GLFWwindow* window, int width, int height );
		static void key_callback_( GLFWwindow* window, int key, int scancode, int action, int mods );
        static void createWindowHints_();
		static void platformDebug_();

    public:
        [[nodiscard]] Window( const char* title, int width, int height );
        [[nodiscard]] GLFWwindow* get() const;
        [[nodiscard]] bool shouldClose() const;
        void swapBuffers() const;
		bool isKeyPressed( int key );
        static void pollEvents();
        static void clear();
		void rename( int title );
		float getAspectRatio() const;

        ~Window();
        Window( const Window& ) = delete;
        Window &operator=( const Window& ) = delete;
    };
}

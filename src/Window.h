#pragma once

#include <string>

struct GLFWwindow;

namespace Engine {
    class Window {
        GLFWwindow* window_{};
        std::string title_;
        int width_;
        int height_;
        void init_();
        static void framebuffer_size_callback_( GLFWwindow* window, int width, int height );
        static void createWindowHints();
		static void platformDebug();

    public:
        [[nodiscard]] Window( const char* title, int width, int height );
        [[nodiscard]] GLFWwindow* get() const;
        [[nodiscard]] bool shouldClose() const;
        void processInput() const;
        void swapBuffers() const;
        static void pollEvents();
        static void clear();
		void rename( int title );

        ~Window();
        Window( const Window& ) = delete;
        Window &operator=( const Window& ) = delete;
    };
}

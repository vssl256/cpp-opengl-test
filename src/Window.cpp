#include "Window.h"

#include <iostream>
#include <ostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace Engine {
    Window::Window( const char* title, const int width, const int height )
        : title_( title ), width_( width ), height_( height ) {
        init_();
    }

    Window::~Window() {
        if ( window_ != nullptr ) {
            glfwDestroyWindow( window_ );
        }
    }

    void Window::init_() {
        if ( !glfwInit() ) {
            std::cerr << "Failed to initialize GLFW" << std::endl;
            return;
        }

		platformDebug();

        createWindowHints();

        window_ = glfwCreateWindow( width_, height_, title_.c_str(), nullptr, nullptr );
        if ( window_ == nullptr ) {
            std::cerr << "Failed to create GLFW window" << std::endl;
            return;
        }
        glfwMakeContextCurrent( window_ );

        if ( !gladLoadGLLoader( reinterpret_cast<GLADloadproc>( glfwGetProcAddress ) ) ) {
            std::cerr << "Failed to initialize GLAD" << std::endl;
            return;
        }

		glfwSwapInterval( 0 );

        glViewport( 0, 0, width_, height_ );

        glfwSetFramebufferSizeCallback( window_, framebuffer_size_callback_ );
    }

	void Window::platformDebug() {
		std::string platform{};
		switch ( glfwGetPlatform() ) {
			case GLFW_PLATFORM_WAYLAND: platform = "Wayland";
										break;
			case GLFW_PLATFORM_X11:		platform = "X11";
										break;
			case GLFW_PLATFORM_WIN32:	platform = "WIN32";
										break;
			case GLFW_PLATFORM_COCOA:	platform = "Cocoa";
										break;
			default:					platform = "Undefined platform";
		}
		std::cout << platform << '\n';
	}

	void Window::rename( int title ) {
		std::string newTitle = title_ + ' ' + std::to_string( title );
		glfwSetWindowTitle( window_, newTitle.c_str() );
	}

    bool Window::shouldClose() const {
        return glfwWindowShouldClose( window_ );
    }

    GLFWwindow* Window::get() const {
        return window_;
    }

    void Window::framebuffer_size_callback_( GLFWwindow*, const int width, const int height ) {
        glViewport( 0, 0, width, height );
    }

    void Window::processInput() const {
        if ( glfwGetKey( window_, GLFW_KEY_ESCAPE ) == GLFW_PRESS ) {
            glfwSetWindowShouldClose( window_, GLFW_TRUE );
        }
    }

    void Window::swapBuffers() const {
        glfwSwapBuffers( window_ );
    }

    void Window::pollEvents() {
        glfwPollEvents();
    }

    void Window::clear() {
        glClearColor( 0.1882f, 0.0392f, 0.1412f, 0.5f );
        glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
    }

    void Window::createWindowHints() {
        glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 3 );
        glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 3 );
        glfwWindowHint( GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE );
		//glfwWindowHint( GLFW_TRANSPARENT_FRAMEBUFFER, GLFW_TRUE );
		glfwWindowHintString( GLFW_WAYLAND_APP_ID, "opengltest" );
    }
}

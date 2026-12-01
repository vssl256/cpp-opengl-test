#include "Window.h"

#include <iostream>
#include <ostream>
#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define BG_COLOR 0.188f, 0.039f, 0.14f, 1.0f

namespace Engine {
    Window::Window( const char* title, const int width, const int height ) :
	title_( title ), width_( width ), height_( height )
	{
        init_();
    }

    Window::~Window()
	{
        if ( window_ != nullptr ) {
            glfwDestroyWindow( window_ );
        }
    }

    void Window::init_()
	{
        if ( !glfwInit() ) {
            std::cerr << "Failed to initialize GLFW" << std::endl;
            return;
        }

		platformDebug_();

        createWindowHints_();

        window_ = glfwCreateWindow( width_, height_, title_.c_str(), nullptr, nullptr );
        if ( window_ == nullptr ) {
            std::cerr << "Failed to create GLFW window" << std::endl;
            return;
        }
        glfwMakeContextCurrent( window_ );
		glfwSetWindowUserPointer( window_, this );

        if ( !gladLoadGLLoader( reinterpret_cast<GLADloadproc>( glfwGetProcAddress ) ) ) {
            std::cerr << "Failed to initialize GLAD" << std::endl;
            return;
        }

		glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );
		glEnable( GL_DEPTH_TEST );
		glEnable( GL_CULL_FACE );
		glLineWidth( 0.1f );
		glPointSize( 2.0f );

		glfwSwapInterval( swapInterval_ );

        glViewport( 0, 0, width_, height_ );

		keys = std::vector< bool >( GLFW_KEY_LAST - 1 );

		initMonitor_();

        glfwSetFramebufferSizeCallback( window_, framebuffer_size_callback_ );
		glfwSetKeyCallback( window_, key_callback_ );
    }

	void Window::platformDebug_()
	{
		std::string platform{};
		switch ( glfwGetPlatform() )
		{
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

	void Window::rename( int title )
	{
		std::string newTitle = title_ + ' ' + std::to_string( title );
		glfwSetWindowTitle( window_, newTitle.c_str() );
	}

	float Window::getAspectRatio() const {
		return static_cast<float>( width_ ) / height_;
	}

	int Window::getWidth() const {
		return width_;
	}

	int Window::getHeight() const {
		return height_;
	}

    bool Window::shouldClose() const
	{
        return glfwWindowShouldClose( window_ );
    }

    GLFWwindow* Window::get() const
	{
        return window_;
    }

    void Window::framebuffer_size_callback_( GLFWwindow* window, const int width, const int height )
	{
        glViewport( 0, 0, width, height );
		auto* self = static_cast<Window*>( glfwGetWindowUserPointer( window ) );
		self->width_ = width;
		self->height_ = height;
    }

	void Window::key_callback_( GLFWwindow* window, int key, int scancode, int action, int mods )
	{
		auto* self = static_cast< Window* >( glfwGetWindowUserPointer( window ) );
		if ( key >= 0 && key <= GLFW_KEY_LAST ) {
			self->keys[ key ] = action != GLFW_RELEASE;
		}
		if ( action == GLFW_PRESS ) {
			if ( self->isKeyPressed( GLFW_KEY_ESCAPE ) )	glfwSetWindowShouldClose( window, GLFW_TRUE );
			if ( self->isKeyPressed( GLFW_KEY_V ) )			self->toggleVsync_();
			if ( self->isKeyPressed( GLFW_KEY_F ) )			self->toggleFullscreen_();
			if ( self->isKeyPressed( GLFW_KEY_P ) )			self->togglePolygonMode_();
		}
	}

	bool Window::isKeyPressed( int key )
	{
		return keys[ key ];
	}

	void Window::togglePolygonMode_()
	{
		glGetIntegerv( GL_POLYGON_MODE, polygonMode_ );
		switch ( polygonMode_[ 1 ] )
		{
			case GL_LINE:
				glPolygonMode( GL_FRONT_AND_BACK, GL_POINT );
				break;
			case GL_FILL:
				glPolygonMode( GL_FRONT_AND_BACK, GL_LINE );
				break;
			case GL_POINT:
				glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );
				break;
		}
	}

	void Window::toggleFullscreen_()
	{
		if ( !isFullscreen_ ) {
			glfwSetWindowMonitor( window_, monitor_, 0, 0, mode_->width, mode_->height, mode_->refreshRate );
		}
		else {
			glfwSetWindowMonitor( window_, nullptr, 0, 0, width_, height_, mode_->refreshRate );
		}
		isFullscreen_ = !isFullscreen_;
	}

	void Window::toggleVsync_()
	{
		swapInterval_ = !swapInterval_;
		glfwSwapInterval( swapInterval_ );
	}

    void Window::swapBuffers() const
	{
        glfwSwapBuffers( window_ );
    }

    void Window::pollEvents()
	{
        glfwPollEvents();
    }

    void Window::clear()
	{
        //glClearColor( 0.1882f, 0.0392f, 0.1412f, 0.5f );
        glClearColor( BG_COLOR );
        glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
    }

	void Window::initMonitor_()
	{
		monitor_ = glfwGetPrimaryMonitor();
		mode_ = glfwGetVideoMode( monitor_ );
	}

    void Window::createWindowHints_()
	{
        glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 3 );
        glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 3 );
        glfwWindowHint( GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE );
		//glfwWindowHint( GLFW_TRANSPARENT_FRAMEBUFFER, GLFW_TRUE );
		glfwWindowHintString( GLFW_WAYLAND_APP_ID, "opengltest" );
    }
}

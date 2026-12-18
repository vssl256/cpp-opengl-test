#include "Window.h"

#include <iostream>
#include <ostream>
#include <vector>
#include <algorithm>
#include <glm/glm.hpp>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define BG_COLOR 0.188f, 0.039f, 0.14f, 1.0f
//#define BG_COLOR 0.0f, 0.502f, 0.502f, 1.0f 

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
		glfwSetInputMode( window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED );
		glfwSetInputMode( window_, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE );

        if ( !gladLoadGLLoader( reinterpret_cast<GLADloadproc>( glfwGetProcAddress ) ) ) {
            std::cerr << "Failed to initialize GLAD" << std::endl;
            return;
        }

		glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );
		glEnable( GL_DEPTH_TEST );

		glEnable( GL_BLEND );
		glBlendFunc( GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA );

		glEnable( GL_CULL_FACE );
		glLineWidth( 0.1f );
		glPointSize( 2.0f );

		glfwSwapInterval( swapInterval_ );

        glViewport( 0, 0, width_, height_ );

		keys = std::vector< bool >( GLFW_KEY_LAST - 1 );
		windowSize_ = ivec2( width_, height_ );

		initMonitor_();

        glfwSetFramebufferSizeCallback( window_, framebuffer_size_callback_ );
		glfwSetKeyCallback( window_, key_callback_ );
		glfwSetCursorPosCallback( window_, mouse_callback_ );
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

	void Window::rename( std::string title )
	{
		std::string newTitle = title_ + ' ' + title;
		glfwSetWindowTitle( window_, newTitle.c_str() );
	}

	float Window::getAspectRatio() const
	{
		return static_cast<float>( width_ ) / height_;
	}

	int Window::getWidth() const
	{
		return width_;
	}

	int Window::getHeight() const
	{
		return height_;
	}

	vec2 Window::getCursorOffset()
	{
		vec2 cursorOffset{ cursorOffset_ };
		cursorOffset_ = vec2( 0.0f );
		return cursorOffset;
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
			if ( action != GLFW_RELEASE ) self->lastKey = key;
		}
		if ( action == GLFW_PRESS ) {
			if ( self->isKeyPressed( GLFW_KEY_ESCAPE ) )		glfwSetWindowShouldClose( window, GLFW_TRUE );
			else if ( self->isKeyPressed( GLFW_KEY_V ) )		self->toggleVsync_();
			else if ( self->isKeyPressed( GLFW_KEY_F ) )		self->toggleFullscreen_();
			else if ( self->isKeyPressed( GLFW_KEY_P ) )		self->togglePolygonMode_();
			else if ( self->isKeyPressed( GLFW_KEY_LEFT_ALT ) )	self->toggleCursor_();
		}
	}

	void Window::mouse_callback_( GLFWwindow* window, double xpos, double ypos )
	{
		auto* self = static_cast<Window*>( glfwGetWindowUserPointer( window ) );
		if ( glfwGetInputMode( self->window_, GLFW_CURSOR ) == GLFW_CURSOR_NORMAL ) { return; }
		if ( self->isFirstFrame_ ) {
			self->cursorPos_ = vec2( xpos, ypos );
			self->isFirstFrame_ = false;
			return;
		}
		self->cursorOffset_.x += xpos - self->cursorPos_.x;
		self->cursorOffset_.y += self->cursorPos_.y - ypos;
		self->cursorPos_ = vec2( xpos, ypos );
	}

	void Window::resetKey( int key )
	{
		keys[ key ] = false;
	}

	bool Window::isKeyPressed( int key )
	{
		return keys[ key ];
	}

	void Window::toggleCursor_()
	{
		switch ( glfwGetInputMode( window_, GLFW_CURSOR ) )
		{
			case GLFW_CURSOR_NORMAL:
				glfwSetInputMode( window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED );
				glfwSetInputMode( window_, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE );
				break;
			case GLFW_CURSOR_DISABLED:
				glfwSetInputMode( window_, GLFW_CURSOR, GLFW_CURSOR_NORMAL );
				isFirstFrame_ = true;
				break;
		}
	}

	void Window::togglePolygonMode_()
	{
		glGetIntegerv( GL_POLYGON_MODE, polygonMode_ );
		switch ( polygonMode_[ 0 ] )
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
			glfwGetWindowPos( window_, &windowPos_.x, &windowPos_.y );
			glfwGetWindowSize( window_, &windowSize_.x, &windowSize_.y );
			glfwSetWindowMonitor( window_, monitor_, 0, 0, mode_->width, mode_->height, mode_->refreshRate );
		}
		else {
			glfwSetWindowMonitor( window_, nullptr, windowPos_.x, windowPos_.y, windowSize_.x, windowSize_.y, mode_->refreshRate );
		}
		isFullscreen_ = !isFullscreen_;
		isFirstFrame_ = true;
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

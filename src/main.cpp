#include <iostream>

#include "Window.h"
#include "Shader.h"
#include "Quad.h"

#include <GLFW/glfw3.h>

using namespace Engine;
int main() {
    {
        Window window{ "C++ GLFW Window", 640, 480 };
        Shader shader{ "a" };
		Quad quad{ -0.5f, -0.5f, 0.5f, 1.0f, 1.0f, &shader };
		double currentTime = glfwGetTime();
		double timeElapsed{};
		int fps{};
        while ( !window.shouldClose() ) {
            window.processInput();

            Window::clear();

            quad.draw();

            window.swapBuffers();
            Window::pollEvents();
			if ( timeElapsed > 1.0 ) {
				fps = 1 / ( glfwGetTime() - currentTime );
				window.rename( fps );
				timeElapsed = 0;

			}
            shader.recompile();
			timeElapsed += glfwGetTime() - currentTime;
			currentTime = glfwGetTime();
        }
    }

    glfwTerminate();

    return 0;
}

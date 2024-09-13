// Access to OpenGL API declarations
#include <GL/glew.h>

// OpenGL Math Library for graphics
#include <glm/glm.hpp>

// OpenGL window management with C API
#include <GLFW/glfw3.h>

// Load Image
#include <stb_image.h>

if (!glfwInit())
{
	std::cout << "GLFW init has failed - abort program!!!" << std::endl;
	return false;
}

// Before asking GLFW to create an OpenGL context, we specify the minimum constraints
// in that context:
glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);
glfwWindowHint(GLFW_DEPTH_BITS, 24);
glfwWindowHint(GLFW_RED_BITS, 8); glfwWindowHint(GLFW_GREEN_BITS, 8);
glfwWindowHint(GLFW_BLUE_BITS, 8); glfwWindowHint(GLFW_ALPHA_BITS, 8);

GLFWwindow* ptr_window = glfwCreateWindow(1280, 720, "HELP ME PLS", NULL, NULL);
if (ptr_window == nullptr)
{
	std::cerr << "GLFW unable to create OpenGL context - abort program\n";
	glfwTerminate();
	return false;
}

glfwMakeContextCurrent(ptr_window);

// this is the default setting ...
glfwSetInputMode(ptr_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

// Part 2: Initialize entry points to OpenGL functions and extensions
GLenum err = glewInit();

if (GLEW_OK != err)
{
	std::cerr << "Unable to initialize GLEW - error: "
		<< glewGetErrorString(err) << " abort program" << std::endl;
	return false;
}
if (GLEW_VERSION_4_5) {
	std::cout << "Using glew version: " << glewGetString(GLEW_VERSION) << std::endl;
	std::cout << "Driver supports OpenGL 4.5\n" << std::endl;
}
else
{
	std::cerr << "Warning: The driver may lack full compatibility with OpenGL 4.5, potentially limiting access to advanced features." << std::endl;
}

while (!glfwWindowShouldClose(ptr_window))
{

}
#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>  
#include <stdio.h>
#include <stdlib.h>

class Application
{
public:
	Application();
	~Application();
	static Application* GetInstance();
	void Run();
	bool Initialize();
	void CreateShaders();
	void CreateModels();

	void error_callback(int error, const char* description);
	void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
	void window_focus_callback(GLFWwindow* window, int focused);
	void window_iconify_callback(GLFWwindow* window, int iconified);
	void window_size_callback(GLFWwindow* window, int width, int height);
	void cursor_callback(GLFWwindow* window, double x, double y);
	void button_callback(GLFWwindow* window, int button, int action, int mode);

private:
	static Application* _instance;
	GLFWwindow* _window;
	GLuint _VBO;
	GLuint _VAO;
	GLuint _vertexShader;
	GLuint _fragmentShader;
	GLuint _shaderProgram;
	GLint _status;

	

};

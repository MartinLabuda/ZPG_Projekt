
#include "Application.h"

float _points[] = {
	 0.0f, 0.0f, 0.0f,
	 0.5f, 0.0f, 0.0f,
	 0.5f, 0.5f, 0.0f,
	 0.0f, 0.5f, 0.0f
};

const char* _vertex_shader =
"#version 330\n"
"layout(location=0) in vec3 vp;"
"void main () {"
"     gl_Position = vec4 (vp, 1.0);"
"}";



const char* _fragment_shader =
"#version 330\n"
"out vec4 frag_colour;"
"void main () {"
"     frag_colour = vec4 (1.0, 1.0, 0.0, 1.0);"
"}";

Application* Application::_instance = nullptr;

Application::Application()
{
	_instance = this;
	_window = nullptr;
	_VBO = 0;
	_VAO = 0;
	_vertexShader = 0;
	_fragmentShader = 0;
	_shaderProgram = 0;
	_status = 0;
}

Application::~Application()
{
}

Application* Application::GetInstance()
{
	return _instance;
}

void Application::Run()
{
	while (!glfwWindowShouldClose(_window))
	{
		// clear color and depth buffer
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glUseProgram(_shaderProgram);
		glBindVertexArray(_VAO);
		// draw triangles
		glDrawArrays(GL_QUADS, 0, 4); //mode,first,count
		// update other events like input handling
		glfwPollEvents();
		// put the stuff we’ve been drawing onto the display
		glfwSwapBuffers(_window);
	}
	glfwDestroyWindow(_window);
	glfwTerminate();
}

bool Application::Initialize()
{
	glfwSetErrorCallback([](int error, const char* description)
		{
			Application::GetInstance()->error_callback(error, description);
		}
	);

	if (!glfwInit()) {
		fprintf(stderr, "ERROR: could not start GLFW3\n");
		return false;
	}

	_window = glfwCreateWindow(800, 600, "ZPG", NULL, NULL);
	if (!_window) {
		glfwTerminate();
		return false;
	}

	glfwMakeContextCurrent(_window);
	glfwSwapInterval(1);

	// start GLEW extension handler
	glewExperimental = GL_TRUE;
	glewInit();

	// get version info
	printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
	printf("Using GLEW %s\n", glewGetString(GLEW_VERSION));
	printf("Vendor %s\n", glGetString(GL_VENDOR));
	printf("Renderer %s\n", glGetString(GL_RENDERER));
	printf("GLSL %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	int major, minor, revision;
	glfwGetVersion(&major, &minor, &revision);
	printf("Using GLFW %i.%i.%i\n", major, minor, revision);

	int width, height;
	glfwGetFramebufferSize(_window, &width, &height);
	float ratio = width / (float)height;
	glViewport(0, 0, width, height);

	// Sets the key callback
	glfwSetKeyCallback(_window, [](GLFWwindow* window, int key, int scancode, int action, int mods) 
		{
			Application::GetInstance()->key_callback(window, key, scancode, action, mods);
		}
	);

	glfwSetCursorPosCallback(_window, [](GLFWwindow* window, double x, double y)
		{
			Application::GetInstance()->cursor_callback(window, x, y);
		}
	);

	glfwSetMouseButtonCallback(_window, [](GLFWwindow* window, int button, int action, int mode) 
		{
			Application::GetInstance()->button_callback(window, button, action, mode);
		}
	);

	glfwSetWindowFocusCallback(_window, [](GLFWwindow* window, int focused) 
		{
			Application::GetInstance()->window_focus_callback(window, focused);
		}
	);

	glfwSetWindowIconifyCallback(_window, [](GLFWwindow* window, int iconified) 
		{
			Application::GetInstance()->window_iconify_callback(window, iconified);
		}
	);

	glfwSetWindowSizeCallback(_window, [](GLFWwindow* window, int width, int height) 
		{
			Application::GetInstance()->window_size_callback(window, width, height);
		});

	return true;
}

void Application::CreateShaders()
{
	//create and compile shaders
	_vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(_vertexShader, 1, &_vertex_shader, NULL);
	glCompileShader(_vertexShader);
	_fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(_fragmentShader, 1, &_fragment_shader, NULL);
	glCompileShader(_fragmentShader);
	_shaderProgram = glCreateProgram();
	glAttachShader(_shaderProgram, _fragmentShader);
	glAttachShader(_shaderProgram, _vertexShader);
	glLinkProgram(_shaderProgram);

	glGetProgramiv(_shaderProgram, GL_LINK_STATUS, &_status);
	if (_status == GL_FALSE)
	{
		GLint infoLogLength;
		glGetProgramiv(_shaderProgram, GL_INFO_LOG_LENGTH, &infoLogLength);
		GLchar* strInfoLog = new GLchar[infoLogLength + 1];
		glGetProgramInfoLog(_shaderProgram, infoLogLength, NULL, strInfoLog);
		fprintf(stderr, "Linker failure: %s\n", strInfoLog);
		delete[] strInfoLog;
	}
}

void Application::CreateModels()
{
	//vertex buffer object (VBO)
	_VBO = 0;
	glGenBuffers(1, &_VBO); // generate the VBO
	glBindBuffer(GL_ARRAY_BUFFER, _VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(_points), _points, GL_STATIC_DRAW);

	//Vertex Array Object (VAO)
	_VAO = 0;
	glGenVertexArrays(1, &_VAO); //generate the VAO
	glBindVertexArray(_VAO); //bind the VAO
	glEnableVertexAttribArray(0); //enable vertex attributes
	glBindBuffer(GL_ARRAY_BUFFER, _VBO);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, NULL);
}

void Application::error_callback(int error, const char* description) 
{ 
	fputs(description, stderr); 
}

void Application::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
		glfwSetWindowShouldClose(window, GL_TRUE);
	printf("key_callback [%d,%d,%d,%d] \n", key, scancode, action, mods);
}

void Application::window_focus_callback(GLFWwindow* window, int focused) 
{ 
	printf("window_focus_callback \n"); 
}

void Application::window_iconify_callback(GLFWwindow* window, int iconified) 
{ 
	printf("window_iconify_callback \n"); 
}

void Application::window_size_callback(GLFWwindow* window, int width, int height) 
{
	printf("resize %d, %d \n", width, height);
	glViewport(0, 0, width, height);
}

void Application::cursor_callback(GLFWwindow* window, double x, double y) 
{
	printf("cursor_callback \n"); 
}

void Application::button_callback(GLFWwindow* window, int button, int action, int mode) 
{
	if (action == GLFW_PRESS) printf("button_callback [%d,%d,%d]\n", button, action, mode);
}




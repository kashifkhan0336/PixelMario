/* TODOS4 V
* Different colored triangles(done)
* Shipping Shader files?? (later)
* Refactoring main.cpp(done)
* EBO(done)
* Wireframe mode(done)
*/

#define STB_IMAGE_IMPLEMENTATION
#include "pch.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Shader.h"
#include <iostream>


void framebuffer_size_callback(GLFWwindow* window, int width, int height);

void processInput(GLFWwindow* window);
int horizontalAxis;
void APIENTRY glDebugCallback(
	GLenum source,
	GLenum type,
	GLuint id,
	GLenum severity,
	GLsizei length,
	const GLchar* message,
	const void* userParam)
{
	std::cerr << "GL DEBUG: " << message << std::endl;
}
int main() {
	//testing ground

	int width, height, nrChannels;

	int totalAttributes;
	/*
	* Vertex data is stored in gpu memory
	* We can manage this memory with VBO
	* VBO can store large number of vertices in gpu memory
	* Once the vertices data is in gpu memory the vertex shader has instant access
	* to those vertices making it faster
	*/
	//define Vertex buffer object
	unsigned int VBO;
	//define Vertex array object
	unsigned int VAO;
	//define Element buffer objec
	unsigned int EBO;
	//triangle coordinates on NDC plane
	//float vertices[] = {
	//	//x,y,z
	//	 	//NDC coordinates
	//	//first triangle
	//	-0.5, 0.5, 0.0, //b
	//	-0.5,-0.5, 0.0, //a
	//	0.5,-0.5,0.0, //c

	////	//second triangle
	//	0.5,0.5,0.0, //d
	//	-0.5,0.5,0.0, //b
	//	0.5,-0.5,0.0 //c
	//};
	
	float vertices[] = {
		// positions          // colors           // texture coords
		 0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,   // top right
		 0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,   // bottom right
		-0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,   // bottom left
		-0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f    // top left 
	};
	//order to draw
	unsigned int indices[] = {
		0, 1, 2, //
		0, 3, 2
	};
	

#pragma region OpenglInit
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);
	GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL", NULL, NULL);
	if (window == NULL) {
		std::cout << "Failed to create window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	if (GLAD_GL_KHR_debug) {
		std::cout << "GL_KHR_debug extension loaded!\n";
		glEnable(GL_DEBUG_OUTPUT);


		glDebugMessageCallback(glDebugCallback, NULL);
	}
	unsigned int buffer;
	glGenBuffers(-1, &buffer);

#pragma endregion

	
	//Testing
	GLuint texture1, texture2;
	glGenTextures(1, &texture1);
	

	//bind texture1 to GL_TEXTURE_2D
	glBindTexture(GL_TEXTURE_2D, texture1);


	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	unsigned char* data = stbi_load("assets/container.jpg", &width, &height, &nrChannels, 0);
	if (data) {
		//upload image data to texture1 through useless GL_TEXTURE_2D
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		std::cout << "Failed to load texture";
	}
	stbi_image_free(data);

	//texture 2
	glGenTextures(1, &texture2);
	glBindTexture(GL_TEXTURE_2D, texture2);


	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	stbi_set_flip_vertically_on_load(true);

	data = stbi_load("assets/awesomeface.png", &width, &height, &nrChannels, 0);
	if (data) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		std::cout << "Failed to load texture";
	}
	stbi_image_free(data);


	//Finalize shaders
	Shader globalShaders{ "vertex.glsl", "fragment.glsl" };

	glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &totalAttributes);
	std::cout << "Maximum number of vertex attributes supported: " << totalAttributes << std::endl;

	//generate buffer id for VAO
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);


	glGenBuffers(1, &EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	//generate buffer id for vbo
	glGenBuffers(1, &VBO);


	//vbo buffer type is GL_ARRAY_BUFFER
	//bind vbo to GL_ARRAY_BUFFER using glBindBuffer
	glBindBuffer(

		GL_ARRAY_BUFFER, //the current active slot for vertex data
		VBO //vertex buffer object
	);

	//remember currently bound buffer is VBO
	//copy vertex data into buffer memory using glBufferData
	/*
		GL_STREAM_DRAW: the data is set only once and used by the GPU at most a few times.
		GL_STATIC_DRAW: the data is set only once and used many times.
		GL_DYNAMIC_DRAW: the data is changed a lot and used many times.
	*/
	//after glBufferData the gpu now has it's own fast copy of vertices
	glBufferData(
		GL_ARRAY_BUFFER,
		sizeof(vertices),
		vertices,
		GL_STATIC_DRAW
	);


	/*
	* now let's tell the opengl how it should interpret the vertex data in memory
	* and how it should connect the vertex data to the vertex shader attributes
	* let me warn you this is alien level shit and confusing as fook
	* please keep writing comments even the smallist detail
	*/


	/*
	* So our vertex buffer data is formatted as follow
	* The position data is stored as 32bit (4 byte)
	* Each position is composed of 3 of those values
	* There is no space or values between each set of 3 values(x,y,z).
	* The values are tightly packed in the array.
	* The first value in the data is at beginning of the buffer
	*/

	//we can tell OpenGL how it should interpret the vertex data (per vertex attribute) using glVertexAttribPointer
	glVertexAttribPointer(
		0, //The data goes to vertex attribute location 0, remeber the layout(location=0)
		3, //Each vertex has 3 float
		GL_FLOAT, //The datatype is float
		GL_FALSE, //Don't normalize them
		8 * sizeof(float), //total size of stride
		(void*)0 //Start reading from the beginning of the buffer
	);
	/*
	* now opengl understands like this
	* each stride is 12 bytes remember
	* bytes 0-11  -> vertex 1 position -> send to location 0 -> becomes aPos
	* bytes 12-23 -> vertex 2 position -> send to location 0 -> becomes aPos
	* bytes 24-35 -> vertex 3 position -> send to location 0 -> becomes aPos
	*/
	//it's just here for some unknown reason 
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
	//Testing ground
	int fragmentColorLocation = glGetUniformLocation(globalShaders.shaderProgram, "ourColor");
	//glUniform1f(glGetUniformLocation(globalShaders.shaderProgram, "Position"), 1.0);
	horizontalAxis = glGetUniformLocation(globalShaders.shaderProgram, "horizontalAxis");
	while (!glfwWindowShouldClose(window))
	{
		//idhar input wala bhaijan
		processInput(window);


		//rendering wala yaha karna hai
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		globalShaders.use();
		glUniform1i(glGetUniformLocation(globalShaders.shaderProgram, "texture1"), 0);
		glUniform1i(glGetUniformLocation(globalShaders.shaderProgram, "texture2"), 1);
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texture1);
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, texture2);
		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		//isko ase he chalne do ye adha samjh aya hai abhi
		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	glfwTerminate();
	return 0;
}
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}
void processInput(GLFWwindow* window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		//glfwSetWindowShouldClose(window, true);		

	}
}
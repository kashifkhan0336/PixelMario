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
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Shader.h"
#include <iostream>
#include "Entity.h"
#include "Mesh.h"
#include "Renderer.h";
#include <vector>
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

void processInput(GLFWwindow* window);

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
//identity matrix 4x4
static glm::mat4 transformationMatrix = glm::mat4(1.0f);
unsigned int VBO;
unsigned int EBO;
const std::vector<float> _vertices = {
	// positions          // colors           // texture coords
	 0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,   // top right
	 0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,   // bottom right
	-0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,   // bottom left
	-0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f    // top left 
};
//order to draw
const std::vector<unsigned int> _indices = {
	0, 1, 2, //
	0, 3, 2
};
static const void test() {

	glGenBuffers(1, &EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(_indices), _indices.data(), GL_STATIC_DRAW);

	//generate buffer id for vbo
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(_vertices), _vertices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(
		0, //The data goes to vertex attribute location 0, remeber the layout(location=0)
		3, //Each vertex has 3 float
		GL_FLOAT, //The datatype is float
		GL_FALSE, //Don't normalize them
		8 * sizeof(float), //total size of stride
		(void*)0 //Start reading from the beginning of the buffer
	);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
}
int main() {
	//testing ground

	

	//vec = trans * vec;
	//std::cout << vec.x << "," << vec.y << "," << vec.z << std::endl;

	int width, height, nrChannels;

	int totalAttributes;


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
	

	const float vertices[] = {
		// positions          // colors           // texture coords
		 0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,   // top right
		 0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,   // bottom right
		-0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,   // bottom left
		-0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f    // top left 
	};
	//order to draw
	const unsigned int indices[] = {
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
+	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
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

#pragma endregion



	std::unordered_map<int, vertexAttrib> _vertexAttribs;
	_vertexAttribs.emplace(0,
		vertexAttrib{ 0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float),(void*)0 });
	_vertexAttribs.emplace(1,
		vertexAttrib{ 1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float),(void*)(3 * sizeof(float)) });
	_vertexAttribs.emplace(2,
		vertexAttrib{ 2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float),(void*)(6 * sizeof(float)) });

	//oop testing



	//Testing
	//GLuint texture1, texture2;
	//glGenTextures(1, &texture1);
	//

	////bind texture1 to GL_TEXTURE_2D
	//glBindTexture(GL_TEXTURE_2D, texture1);


	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	//unsigned char* data = stbi_load("assets/container.jpg", &width, &height, &nrChannels, 0);
	//if (data) {
	//	//upload image data to texture1 through useless GL_TEXTURE_2D
	//	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
	//	glGenerateMipmap(GL_TEXTURE_2D);
	//}
	//else {
	//	std::cout << "Failed to load texture";
	//}
	//stbi_image_free(data);

	////texture 2
	//glGenTextures(1, &texture2);
	//glBindTexture(GL_TEXTURE_2D, texture2);


	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	//stbi_set_flip_vertically_on_load(true);

	//data = stbi_load("assets/awesomeface.png", &width, &height, &nrChannels, 0);
	//if (data) {
	//	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	//	glGenerateMipmap(GL_TEXTURE_2D);
	//}
	//else {
	//	std::cout << "Failed to load texture";
	//}
	//stbi_image_free(data);

	//Finalize shaders
	Shader globalShaders{ "vertex.glsl", "fragment.glsl" };


	Renderer renderer{};
	Mesh mesh{ _vertices, _indices, _vertexAttribs };
	Entity rect{ mesh };
	renderer.render(rect);
	
	//Testing ground
	globalShaders.use();
	//globalShaders.setInt("texture1", 0);
	//globalShaders.setInt("texture2", 1);
	while (!glfwWindowShouldClose(window))
	{
		//idhar input wala bhaijan
		processInput(window);


		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		//glActiveTexture(GL_TEXTURE0);
		//glBindTexture(GL_TEXTURE_2D, texture1);
		//glActiveTexture(GL_TEXTURE1);
		//glBindTexture(GL_TEXTURE_2D, texture2);

		/* first object */
		//reset transformation matrix to identity matrix
		transformationMatrix = glm::mat4(1.0f);
		//apply translate transformation
		transformationMatrix = glm::translate(
			transformationMatrix, 
			glm::vec3(-0.5, -0.5, 0.0)
		);
		//apply rotate transformation
		transformationMatrix = glm::rotate(transformationMatrix, 
			(float)sin(glfwGetTime()), 
			glm::vec3(0.0, 0.0, 1.0)
		);
		//send transformation matrix to vertex shader as uniform
		glUniformMatrix4fv(glGetUniformLocation(globalShaders.shaderProgram, "transformation"),
			1, //Number of matrices
			GL_FALSE, // Transpose?
			glm::value_ptr(transformationMatrix) //covert glm's matrix for gl
		);
		//render the object
		renderer.bind();
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

		/* second object */
		//reset transformation matrix to identity matrix
		transformationMatrix = glm::mat4(1.0f);
		//apply translate transformation
		float scaleAmount = (float)sin(glfwGetTime());
		transformationMatrix = glm::scale(
			transformationMatrix,
			glm::vec3(scaleAmount, scaleAmount, scaleAmount)
		);
		//apply rotate transformation
		/*transformationMatrix = glm::rotate(transformationMatrix,
			(float)glfwGetTime(),
			glm::vec3(0.0, 0.0, 1.0)
		);*/
		//send transformation matrix to vertex shader as uniform
		glUniformMatrix4fv(glGetUniformLocation(globalShaders.shaderProgram, "transformation"),
			1, //Number of matrices
			GL_FALSE, // Transpose?
			glm::value_ptr(transformationMatrix) //covert glm's matrix for gl
		);
		//render the object
		renderer.bind();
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
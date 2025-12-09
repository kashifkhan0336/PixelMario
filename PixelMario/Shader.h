#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
enum class CompileType
{
	VERTEX_SHADER, FRAGMENT_SHADER, PROGRAM
};
class Shader {
public:
	unsigned int shaderProgram;
	Shader(const char* vertexPath, const char* fragmentPath) {
		std::ifstream vShaderFile, fShaderFile;
		std::string vShaderCode, fShaderCode;
		vShaderFile.exceptions(std::ifstream::badbit | std::ifstream::failbit);
		fShaderFile.exceptions(std::ifstream::badbit | std::ifstream::failbit);
		
		try {
			std::cout << "1";
			vShaderFile.open(vertexPath);
			fShaderFile.open(fragmentPath);
			std::cout << "2";
			std::stringstream vShaderStream, fShaderStream;

			vShaderStream << vShaderFile.rdbuf();
			fShaderStream << fShaderFile.rdbuf();
			std::cout << "3";
			vShaderFile.close();
			fShaderFile.close();
			std::cout << "4";
			vShaderCode = vShaderStream.str();
			fShaderCode = fShaderStream.str();
			std::cout << "5";
			std::cout << vShaderCode << std::endl;
			std::cout << fShaderCode << std::endl;
			vertexShaderParsed = vShaderCode.c_str();
			fragmentShaderParsed = fShaderCode.c_str();
		}
		catch (std::ifstream::failure e) {
			std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
		}
		vertexShader = glCreateShader(GL_VERTEX_SHADER);

		//attaching shader source to shader object
		glShaderSource(vertexShader, 1, &vertexShaderParsed, NULL);

		//compiling shader
		glCompileShader(vertexShader);
		checkCompileErrors(vertexShader, CompileType::VERTEX_SHADER);

		fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(fragmentShader, 1, &fragmentShaderParsed, NULL);
		glCompileShader(fragmentShader);
		checkCompileErrors(fragmentShader, CompileType::FRAGMENT_SHADER);


		shaderProgram = glCreateProgram();

		glAttachShader(shaderProgram, vertexShader);
		glAttachShader(shaderProgram, fragmentShader);

		glLinkProgram(shaderProgram);
		checkCompileErrors(shaderProgram, CompileType::PROGRAM);

		glUseProgram(shaderProgram);
		//std::cout << "SUCCESS::SHADER::VERTEX::COMPILATION_COMPLETED\n" << std::endl;
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);
	}
	void use() const{
		glUseProgram(shaderProgram);
	}
	void setBool(const std::string &name, bool value) {
		glUniform1i(glGetUniformLocation(shaderProgram, name.c_str()), value);
	};
	void setFloat(const std::string& name, float value) {
		glUniform1i(glGetUniformLocation(shaderProgram, name.c_str()), value);

	};
	void setInt(const std::string& name, int value) {
		glUniform1i(glGetUniformLocation(shaderProgram, name.c_str()), value);

	};
private:
	const char* vertexShaderParsed;
	const char* fragmentShaderParsed;
	unsigned int vertexShader;
	unsigned int fragmentShader;
	
	void checkCompileErrors(unsigned int object, CompileType type) const {
		if (type != CompileType::PROGRAM) {
			//we need to check if the compilation was successfull or not
			int success;
			char infoLog[512];
			//we can check it with glGetShaderiv
			glGetShaderiv(object, GL_COMPILE_STATUS, &success);
			if (!success) {
				//if compilation fails retieve the error message
				glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
				std::cout << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
			}
		}
		else {
			int success;
			char infoLog[512];
			glGetProgramiv(object, GL_LINK_STATUS, &success);
			if (!success) {
				glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
				std::cout << "ERROR::SHADER::LINKING_FAILED\n" << infoLog << std::endl;
			}
		}
	}
};
#endif
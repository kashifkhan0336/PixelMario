#include "pch.h"
#include "Material.h"
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION

Material::Material()
{
}

Material::Material(const char* texturePath)
{
	glGenTextures(1, &m_texture);
	glBindTexture(GL_TEXTURE_2D, m_texture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	m_data = stbi_load(texturePath, &m_width, &m_height, &m_nrChannels, 0);
	if (m_data) {
		//upload image data to texture1 through useless GL_TEXTURE_2D
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, m_width, m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, m_data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		std::cout << "Failed to load texture";
	}
}
const GLuint Material::getTexture() const
{
	return m_texture;
}
unsigned char* m_data;
GLuint m_texture;
int m_width, m_height, m_nrChannels;

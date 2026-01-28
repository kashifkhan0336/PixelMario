#pragma once
#include <string>
#include <glad/glad.h>
class Material
{
public:
	Material();
	Material(const char* texturePath);
	const GLuint getTexture() const;
private:
	unsigned char* m_data;
	GLuint m_texture;
	int m_width, m_height, m_nrChannels;
};


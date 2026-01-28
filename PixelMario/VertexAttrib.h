#include "pch.h"
#include <glad/glad.h>

struct vertexAttrib
{
	GLuint index;
	GLint size;
	GLenum type;
	GLboolean normalized;
	GLsizei stride;
	void* offset;
};
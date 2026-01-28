#pragma once
#include <glad/glad.h>
#include "Entity.h"
class Renderer
{
public:
	GLuint VAO;
	Renderer();
	void bind() const;
	void render(Entity& entity);
};


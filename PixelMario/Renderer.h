#pragma once
#include <glad/glad.h>
#include "Entity.h"
class Renderer
{
public:
	GLuint VAO;
	Renderer();
	void bind() const;
	void bind(Entity& entity);
	void render(Entity& entity);
	void draw(Entity& entity) const;
};


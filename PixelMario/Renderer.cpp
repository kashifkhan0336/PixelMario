#include "pch.h"
#include "Renderer.h"
#include <glad/glad.h>
GLuint VAO;
Renderer::Renderer() {
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);
}
void Renderer::bind() const {
	glBindVertexArray(VAO);
}

void Renderer::bind(Entity& entity)
{
	for (const auto& [index, attrib] : entity.getMesh().m_vertexAttribs) {
		std::cout << index;
		glVertexAttribPointer(
			attrib.index, //The data goes to vertex attribute location 0, remeber the layout(location=0) //index
			attrib.size, //Each vertex has 3 float //vertice count
			attrib.type, //The datatype is float
			attrib.normalized, //Don't normalize them
			attrib.stride, //total size of stride
			(void*)attrib.offset //Start reading from the beginning of the buffer
		);
		glEnableVertexAttribArray(attrib.index);
	}
}

void Renderer::render(Entity& entity)
{
	//entity.getMesh().m_vertexAttribs;
}

void Renderer::draw(Entity& entity) const
{
	glBindTexture(GL_TEXTURE_2D, entity.getMaterial().getTexture());
	glBindVertexArray(VAO);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}
	
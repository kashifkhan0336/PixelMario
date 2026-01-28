#include "pch.h"
#include "Mesh.h"
#include <iostream>
#include <vector>
#include <glad/glad.h>
#include <unordered_map>


Mesh::Mesh()
{
}

Mesh::Mesh(const std::vector<float>& vertices, 
	const std::vector<unsigned int>& indices, 
	std::unordered_map<int, vertexAttrib> vertexAttribs) {
	m_vertices = vertices;
	m_indices = indices;
	m_vertexAttribs = vertexAttribs;
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(
		GL_ARRAY_BUFFER,
		m_vertices.size() * sizeof(float),
		m_vertices.data(),
		GL_STATIC_DRAW
	);

	glGenBuffers(1, &EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_indices.size() * sizeof(float), m_indices.data(), GL_STATIC_DRAW);


}

const void Mesh::init()
{
	
}

std::vector<float> m_vertices;
std::vector<unsigned int> m_indices;
std::unordered_map<int, vertexAttrib> m_vertexAttribs;


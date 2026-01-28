#pragma once
#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
#include "VertexAttrib.h"
class Mesh {
public:
    Mesh();
    Mesh(const std::vector<float>& vertices,
        const std::vector<unsigned int>& indices,
        const std::unordered_map<int, vertexAttrib> vertexAttribs
    );
    const void init();
    std::vector<float> m_vertices;
    std::vector<unsigned int> m_indices;
    std::unordered_map<int, vertexAttrib> m_vertexAttribs;

private:
    unsigned int VBO;
    unsigned int EBO;
};


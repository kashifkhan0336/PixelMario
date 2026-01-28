#pragma once
#include "Mesh.h"
class Entity
{
public:
	Entity(Mesh meshID);
	const Mesh getMesh();
private:
	Mesh m_meshID;
};


#pragma once
#include "Mesh.h"
#include "Material.h"
class Entity
{
public:
	Entity(Mesh meshID, Material materialID);
	const Mesh getMesh();
	const Material getMaterial();
private:
	Mesh m_meshID;
	Material m_materialID;
};


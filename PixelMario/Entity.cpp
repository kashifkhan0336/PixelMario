#include "pch.h"
#include "Entity.h"
#include "Mesh.h"

Entity::Entity(Mesh meshID, Material materialID)
{
	m_meshID = meshID;
	m_materialID = materialID;
}
const Mesh Entity::getMesh()
{

		return m_meshID;

}
const Material Entity::getMaterial()
{
	return m_materialID;
}
Mesh m_meshID;
Material m_materialID;

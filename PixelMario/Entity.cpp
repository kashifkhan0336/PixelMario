#include "pch.h"
#include "Entity.h"
#include "Mesh.h"

Entity::Entity(Mesh meshID)
{
	m_meshID = meshID;
}
const Mesh Entity::getMesh()
{

		return m_meshID;

}
Mesh m_meshID;

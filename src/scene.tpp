#include "entity.hpp"
#include "entityref.hpp"
#include "scene.hpp"

template <ComponentType FType, ComponentType... TComp>
EntityRef Scene::createEntity(const std::string& name, FType component, TComp... components) {
	auto entie = Entity::create(name, m_self, component, components...);
	m_entities.push_back(entie);
	entie->m_scene = m_self;
	return EntityRef(entie);
}

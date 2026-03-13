#include "entity.hpp"
#include "scene.hpp"

Game& Entity::game() { return scene().game(); }

Scene& Entity::scene() {
	if (m_scene.expired())
		throw std::runtime_error("The Entity is not bound to a Scene!");
	return *m_scene.lock();
}

std::shared_ptr<Entity> Entity::create(const std::string& name, std::weak_ptr<Scene> scene) {
	auto var = std::make_shared<Entity>();
	var->m_scene = scene;
	var->m_self = var;
	var->m_name = name;
	return var;
}

EntityRef Entity::ref() { return scene().findEntity(*m_self.lock()); }

void Entity::frame(float deltaTime) {
	for (auto& component : m_components) {
		component.second->frame(deltaTime);
	}
}
void Entity::destroy() {
	for (auto& component : m_components) {
		component.second->destroy();
	}
}

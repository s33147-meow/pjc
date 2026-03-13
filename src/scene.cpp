#include "scene.hpp"
#include "components/drawablecomponent.hpp"
#include "entityref.hpp"
#include <algorithm>
#include <ranges>

EntityRef Scene::createEntity(const std::string& name) {
	auto entie = Entity::create(name, m_self);
	m_entities.push_back(entie);
	return EntityRef(entie);
}

void Scene::draw(sf::RenderTarget& target) {
	target.clear(sf::Color::Black);

	auto drawables = std::vector<ComponentRef<DrawableComponent>>();

	for (const auto& e : m_entities) {
		if (e->hasComponent<DrawableComponent>()) {
			drawables.push_back(e->getComponent<DrawableComponent>());
		}
	}

	std::ranges::sort(drawables, std::ranges::less(), [](ComponentRef<DrawableComponent> ref) -> int {
		return ref->sortOrder;
	});

	for (auto& drawable : drawables) {
		drawable->draw(target);
	}
}

Game& Scene::game() {
	if (m_game.expired())
		throw std::runtime_error("The scene is not assigned to a Game instance!");
	return *m_game.lock();
}

std::vector<EntityRef> Scene::findEntities(const std::string& name) {
	auto vector = std::vector<EntityRef>();
	for (auto& entity : m_entities) {
		if (entity->name() == name)
			vector.push_back(EntityRef(entity));
	}

	return vector;
}

EntityRef Scene::findEntity(const std::string& name) {
	auto entities = findEntities(name);
	if (entities.size() == 0)
		return EntityRef();
	return entities[0];
}

void Scene::frame() {
	for (auto& entie : m_entities) {
		entie->frame();
	}
}

Scene::~Scene() {}

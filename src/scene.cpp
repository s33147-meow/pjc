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

void Scene::destroyEntity(EntityRef entity) {
	if (!entity)
		throw std::runtime_error("Cannot delete a dead entity!");
	auto it = std::ranges::find_if(m_entities, [&entity](std::shared_ptr<Entity>& a) -> bool {
		return a.get() == entity.__entity.value().lock().get();
	});
	if (it == m_entities.cend())
		throw std::runtime_error("Okay what the fuck");
	(*it)->destroy();
	m_entities.erase(it);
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

EntityRef Scene::findEntity(const Entity& entity) {
	auto it = std::ranges::find_if(m_entities, [addr = &entity](std::shared_ptr<Entity> ptr) -> bool {
		return ptr.get() == addr;
	});
	if (it == m_entities.cend()) {
		return EntityRef();
	}
	return EntityRef(*it);
}

void Scene::frame(float deltaTime) {
	for (auto& entie : m_entities) {
		entie->frame(deltaTime);
	}
}

Scene::~Scene() {}

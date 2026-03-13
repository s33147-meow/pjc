#pragma once

#include "entity.hpp"
#include "eve.hpp"
#include <SFML/Graphics.hpp> // todo: isolate this. scenes should probably have sub-classes for different graphics backends or sth.
#include <memory>
#include <vector>

class Game;
class EntityRef;

class Scene {
	private:
		bool m_isActive;
		std::vector<std::shared_ptr<Entity>> m_entities;
		std::shared_ptr<Eve> m_eventSystem;
		std::weak_ptr<Game> m_game;

	protected:
		std::weak_ptr<Scene> m_self;
		inline bool isActive() const { return m_isActive; }

		virtual void create() = 0;
		virtual void destroy() = 0;
		virtual void frame(float deltaTime);
		virtual void draw(sf::RenderTarget& target);

	public:
		EntityRef createEntity(const std::string& name);
		template <ComponentType FType, ComponentType... TComp>
		EntityRef createEntity(const std::string& name, FType component, TComp... components);
		void destroyEntity(EntityRef entity);
		inline const Eve& eve() const { return *m_eventSystem; }
		Scene(std::weak_ptr<Game> game) : m_game(game), m_eventSystem(std::make_shared<Eve>()) {}
		Game& game();

		std::vector<EntityRef> findEntities(const std::string& name);
		EntityRef findEntity(const std::string& name);
		EntityRef findEntity(const Entity& entity);

		virtual ~Scene();

		friend Game;
};

#include "scene.tpp"

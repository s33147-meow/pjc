#pragma once

#include "entity.hpp"
#include "eve.hpp"
#include <memory>
#include <vector>

class Game;

class Scene {
	private:
		std::vector<std::shared_ptr<Entity>> m_entities;
		Eve m_eventSystem;
		bool m_isActive;
		std::weak_ptr<Game> m_game;

		Scene(std::shared_ptr<Game> game) : m_game(game) {}

	protected:
		inline bool isActive() const { return m_isActive; }
		inline const Eve& getEventSystem() const { return this->m_eventSystem; }
		virtual void create() = 0;
};
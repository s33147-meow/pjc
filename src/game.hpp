#pragma once

#include <SFML/Graphics.hpp>

#include "eve.hpp"

class Scene;

class Game {
	private:
		sf::RenderWindow m_gameWindow;
		bool m_isRunning;
		Eve m_eventSystem;

	public:
		template <SceneType T> void loadScene();

		void initialize(const std::string& windowTitle, const sf::Vector2u& windowSize);
		void run();
		void stop();

		inline const Eve& getEventSystem() const { return this->m_eventSystem; }
};

#include "game.tpp"

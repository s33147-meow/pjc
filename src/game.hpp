#pragma once

#include <SFML/Graphics.hpp>

#include "eve.hpp"

class Game {
	private:
		sf::RenderWindow m_gameWindow;
		bool m_isRunning;
		Eve m_eventSystem;

	public:
		void initialize(const std::string& windowTitle, const sf::Vector2u& windowSize);
		void run();
		void stop();

		const Eve& getEventSystem() const;
};
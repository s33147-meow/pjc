#pragma once

#include <SFML/Graphics.hpp>

class Game {
   private:
	sf::RenderWindow m_gameWindow;
	bool m_isRunning;

   public:
	void initialize(const std::string& windowTitle,
					const sf::Vector2u& windowSize);
	void run();
	void stop();
};
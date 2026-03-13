#include <SFML/Graphics.hpp>
#include "game.hpp"
#include <iostream>

void Game::initialize(const std::string& windowTitle, const sf::Vector2u& windowSize) {
	this->m_gameWindow = sf::RenderWindow(sf::VideoMode(windowSize), windowTitle, sf::Style::Titlebar);

}

void Game::run() {
	if (this->m_isRunning) throw std::runtime_error("Attempted to run the game twice.");
	this->m_isRunning = true;

	while (this->m_isRunning) {
		while (auto event = this->m_gameWindow.pollEvent()) {
			std::cerr << typeid(event).hash_code() << '\n';
		}

		this->m_gameWindow.display();
	}
}

void Game::stop() {
	this->m_isRunning = false;
}

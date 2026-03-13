#include "game.hpp"
#include "eve.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>

void Game::initialize(const std::string& windowTitle, const sf::Vector2u& windowSize) {
	this->m_gameWindow = sf::RenderWindow(sf::VideoMode(windowSize), windowTitle, sf::Style::Titlebar);
	this->m_eventSystem = Eve();
}

void Game::run() {
	if (this->m_isRunning)
		throw std::runtime_error("Attempted to run the game twice.");
	this->m_isRunning = true;

	while (this->m_isRunning) {
		while (auto event = this->m_gameWindow.pollEvent()) {
			this->m_eventSystem.invokeInternalEvent(*event);
		}

		this->m_gameWindow.display();
	}
}

void Game::stop() { this->m_isRunning = false; }

const Eve& Game::getEventSystem() const { return this->m_eventSystem; }

#include "game.hpp"
#include "eve.hpp"
#include "events/close.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>

void Game::registerDefaultHandlers() { this->m_eventSystem.registerSubsystem(this->m_internalEventSystem); }

void Game::unregisterDefaultHandlers() { this->m_eventSystem.unregisterSubsystem(this->m_internalEventSystem); }

void Game::defaultCloseHandler(const CloseEvent& event) {
	std::cout << "CLOSE \n";
	this->stop();
}

std::shared_ptr<Game> Game::create() {
	auto game = std::make_shared<Game>();
	game->m_self = std::weak_ptr<Game>(game);
	return game;
}

void Game::initialize(const std::string& windowTitle, const sf::Vector2u& windowSize) {
	this->m_gameWindow = sf::RenderWindow(sf::VideoMode(windowSize), windowTitle, sf::Style::Titlebar);
	this->m_eventSystem = Eve();
	this->m_internalEventSystem = std::make_shared<Eve>();

	this->m_internalEventSystem->registerHandler<CloseEvent>(&Game::defaultCloseHandler, this->m_self);
	this->registerDefaultHandlers();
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

		this->m_eventSystem.nextTick();
	}
}

void Game::stop() { this->m_isRunning = false; }

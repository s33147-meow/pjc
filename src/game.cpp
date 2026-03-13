#include "game.hpp"
#include "assman.hpp"
#include "eve.hpp"
#include "events/close.hpp"
#include "scene.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>

void Game::registerDefaultHandlers() { m_eventSystem.registerSubsystem(m_internalEventSystem); }

void Game::unregisterDefaultHandlers() { m_eventSystem.unregisterSubsystem(m_internalEventSystem); }

void Game::defaultCloseHandler(const CloseEvent& event) {
	std::cout << "CLOSE \n";
	stop();
}

std::shared_ptr<Game> Game::create() {
	auto game = std::make_shared<Game>();
	game->m_self = std::weak_ptr<Game>(game);
	return game;
}

void Game::initialize(const std::string& windowTitle, const sf::Vector2u& windowSize) {
	m_gameWindow = sf::RenderWindow(sf::VideoMode(windowSize), windowTitle, sf::Style::Titlebar);
	m_eventSystem = Eve();
	m_internalEventSystem = std::make_shared<Eve>();
	m_assMan = std::make_shared<AssMan>();

	m_internalEventSystem->registerHandler<CloseEvent>(&Game::defaultCloseHandler, m_self);
	registerDefaultHandlers();
}

void Game::run() {
	if (m_isRunning)
		throw std::runtime_error("Attempted to run the game twice.");
	m_isRunning = true;

	auto clock = sf::Clock();

	while (m_isRunning) {
		while (auto event = m_gameWindow.pollEvent()) {
			m_eventSystem.invokeInternalEvent(*event);
		}
		float dt = clock.restart().asSeconds();

		m_currentScene->frame(dt);
		m_currentScene->draw(m_gameWindow);
		m_gameWindow.display();
		m_eventSystem.nextTick(dt);
	}
}

void Game::stop() { m_isRunning = false; }

#pragma once

#include <SFML/Graphics.hpp>

#include "eve.hpp"
#include "events/close.hpp"

class Scene;

class Game {
	private:
		sf::RenderWindow m_gameWindow;
		bool m_isRunning;
		Eve m_eventSystem;

		std::shared_ptr<Eve> m_internalEventSystem; // game could just own this but we require a shared pointer as
													// registering subsystems is generalized
		std::weak_ptr<Game> m_self;

		void defaultCloseHandler(const CloseEvent& event);

	public:
		static std::shared_ptr<Game> create();

		void registerDefaultHandlers();
		void unregisterDefaultHandlers();
		template <SceneType T> void loadScene();

		void initialize(const std::string& windowTitle, const sf::Vector2u& windowSize);
		void run();
		void stop();

		inline const Eve& getEventSystem() const { return this->m_eventSystem; }
};

#include "game.tpp"

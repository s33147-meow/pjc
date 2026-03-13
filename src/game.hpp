#pragma once

#include <SFML/Graphics.hpp>

#include "assman.hpp"
#include "eve.hpp"
#include "events/close.hpp"
#include "scene.hpp"

class Game {
	private:
		sf::RenderWindow m_gameWindow;
		bool m_isRunning;
		Eve m_eventSystem;

		std::weak_ptr<Game> m_self;
		std::shared_ptr<Eve> m_internalEventSystem; // game could just own this but we require a shared pointer as
													// registering subsystems is generalized
		std::shared_ptr<Scene> m_currentScene;
		std::shared_ptr<AssMan> m_assMan;

		void defaultCloseHandler(const CloseEvent& event);

	public:
		static std::shared_ptr<Game> create();

		void registerDefaultHandlers();
		void unregisterDefaultHandlers();
		template <SceneType T> void loadScene();

		void initialize(const std::string& windowTitle, const sf::Vector2u& windowSize);
		void run();
		void stop();

		inline const Eve& eve() const { return m_eventSystem; }
		inline AssMan& assman() const { return *m_assMan.get(); }
};

#include "game.tpp"

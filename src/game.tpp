#include "game.hpp"

template <SceneType T> void Game::loadScene() {
	if (m_currentScene) {
		m_eventSystem.unregisterSubsystem(m_currentScene->m_eventSystem);
		m_currentScene->destroy();
	}

	auto scenePtr = std::make_shared<T>(m_self);
	m_currentScene = std::dynamic_pointer_cast<Scene>(scenePtr);
	scenePtr->m_self = std::weak_ptr(m_currentScene);
	scenePtr->create();

	m_eventSystem.registerSubsystem(scenePtr->m_eventSystem);
}
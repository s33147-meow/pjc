#pragma once

#include "../scene.hpp"

class Game;

class MainGameScene : public Scene {
	private:
	public:
		MainGameScene(std::weak_ptr<Game> game) : Scene(game) {}
		void create() override;
		void destroy() override;
		friend Game;

	private:
		int colorbit;
		void makeWord();
};
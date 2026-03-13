#pragma once

#include "../scene.hpp"

class Game;

class MenuScene : public Scene {
	private:
	public:
		MenuScene(std::weak_ptr<Game> game) : Scene(game) {}
		void create() override;
		void destroy() override;
		friend Game;
};
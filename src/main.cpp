#include "game.hpp"
#include "typer/maingame.hpp"

int main(int, char**) {
	auto game = Game::create();
	game->initialize("PJC Game", {800, 600});
	game->loadScene<MainGameScene>();
	game->run();
}

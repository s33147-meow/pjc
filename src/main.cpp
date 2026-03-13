#include "components/testcomponent.hpp"
#include "components/transformcomponent.hpp"
#include "entity.hpp"
#include "events/click.hpp"
#include "events/close.hpp"
#include "game.hpp"
#include <filesystem>

int main(int, char**) {
	auto game = Game::create();
	game->initialize("PJC Game", {800, 600});
	game->run();
}

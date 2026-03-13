#include <filesystem>
#include "game.hpp"

int main(int, char**) {
	auto game = Game();
	game.initialize("PJC Game", { 800, 600 });
	game.run();
}

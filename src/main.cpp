#include <filesystem>
#include "game.hpp"
#include "evehandler.hpp"
#include "events/close.hpp"
#include "events/click.hpp"

class TestEventHandler : public EveHandler<CloseEvent> {
	void handle(const CloseEvent& ev) override {

	}
};

int main(int, char**) {
	auto game = Game();
	game.initialize("PJC Game", { 800, 600 });
	auto testhandler = TestEventHandler();
	game.getEventSystem().registerHandler(testhandler);
	game.run();
}

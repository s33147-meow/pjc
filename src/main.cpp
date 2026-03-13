#include "events/click.hpp"
#include "events/close.hpp"
#include "game.hpp"
#include <filesystem>

class Handler {

	public:
		int index;
		void handleClick(ClickEvent c) { std::cout << this->index << "\n"; }
};

int main(int, char**) {
	auto game = Game();
	game.initialize("PJC Game", {800, 600});
	// auto clickEventHandler = [](ClickEvent c) {

	// };
	// game.getEventSystem().registerHandler<ClickEvent>(clickEventHandler);
	// game.getEventSystem().unregisterHandler<ClickEvent>(clickEventHandler);

	auto handlerObject1 = Handler(1);
	auto handlerObject2 = Handler(2);
	// game.getEventSystem().registerHandler<ClickEvent>(
	// 	std::bind(&Handler::handleClick, handlerObject1)
	// );
	game.run();
}

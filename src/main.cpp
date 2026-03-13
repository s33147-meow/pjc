#include "events/click.hpp"
#include "events/close.hpp"
#include "game.hpp"
#include <filesystem>

class Handler {

	public:
		int index;
		void handleClick(const ClickEvent& c) { std::cout << this->index << "\n"; }
};

int main(int, char**) {
	auto game = Game();
	game.initialize("PJC Game", {800, 600});
	// auto clickEventHandler = [](ClickEvent c) {

	// };
	// game.getEventSystem().registerHandler<ClickEvent>(clickEventHandler);
	// game.getEventSystem().unregisterHandler<ClickEvent>(clickEventHandler);

	auto ptr = &Handler::handleClick;

	auto handlerObject1 = Handler(1);
	auto handlerObject2 = Handler(2);

	// auto eventPtr = game.getEventSystem().registerHandler<ClickEvent>([](const ClickEvent& e)
	// {});
	//  game.getEventSystem().registerHandler<ClickEvent>(
	//  	std::bind(&Handler::handleClick, &handlerObject2, std::placeholders::_1)
	//  );

	game.getEventSystem().registerHandler<ClickEvent>(&Handler::handleClick, handlerObject1);
	// game.getEventSystem().registerHandler<ClickEvent>(&Handler::handleClick, handlerObject2);

	// game.getEventSystem().unregisterHandler<ClickEvent>(eventPtr);
	game.run();
}

#include "events/click.hpp"
#include "events/close.hpp"
#include "game.hpp"
#include <filesystem>

class Handler {

	public:
		int index;
		std::string name;

		Handler(const std::string& name, int index) {
			this->name = name;
			this->index = index;

			std::cout << this->name << " is born\n";
		}

		void handleClick(const ClickEvent& c) {
			std::cout << this->name << " says " << this->index << "\n";
		}

		~Handler() {
			std::cout << this->name << " dies\n";
			this->index = -1;
		}
};

int main(int, char**) {
	auto game = Game();
	game.initialize("PJC Game", {800, 600});

	{
		auto jacek = Handler("Jacek", 0); // jacek born
		game.getEventSystem().registerHandler<ClickEvent>(&Handler::handleClick, jacek);

		jacek.index++;
		game.getEventSystem().emit(ClickEvent());

		// jacek dies
	}

	game.getEventSystem().emit(ClickEvent()); // fucking afterlife.

	game.getEventSystem().emit(ClickEvent()); // fucking afterlife.
}

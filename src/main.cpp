#include "components/testcomponent.hpp"
#include "components/transformcomponent.hpp"
#include "entity.hpp"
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

		void handleClick(const ClickEvent& c) { std::cout << this->name << " says " << this->index << "\n"; }

		void handleClose(const CloseEvent& c) { std::cout << this->name << " says " << this->index << "\n"; }

		~Handler() {
			std::cout << this->name << " dies\n";
			this->index = -1;
		}
};

int main(int, char**) {
	auto game = Game();
	game.initialize("PJC Game", {800, 600});

	{
		auto jacek = std::shared_ptr<Handler>(new Handler("Jacek", 0)); // jacek born

		auto handle = game.getEventSystem().registerHandler<ClickEvent>([](const ClickEvent& event) {
			static int i = 0;
			std::cout << "Test click event" << i++ << "\n";
		});
		auto other = game.getEventSystem().registerHandler<ClickEvent>(&Handler::handleClick, jacek);

		jacek->index++;
		game.getEventSystem().emit(ClickEvent());
		game.getEventSystem().unregisterHandler<ClickEvent>(other);
	}

	game.getEventSystem().emit(ClickEvent());

	auto entie = Entity::create("Testable");
	entie->addComponent<TestComponent>();
	auto myc = entie->getComponent<TestComponent>();
	myc->changePosition(0, 0);
	entie->addComponents(TransformComponent());
	myc->start();
	myc->changePosition(3, 4);

	entie.reset();
	myc->changePosition(3, 4);
	// entie->removeComponent<TransformComponent>();
}

#include "maingame.hpp"
#include "../components/drawablecomponent.hpp"
#include "../components/textdrawablecomponent.hpp"
#include "../entityref.hpp"
#include "../events/click.hpp"
#include "../events/tick.hpp"
#include "../game.hpp"
#include "menu.hpp"
#include "wordcomponent.hpp"
#include "worddoneevent.hpp"

void MainGameScene::create() {
	eve().registerHandler<WordDoneEvent>(
		[self = this->m_self](const WordDoneEvent& event) {
			std::cout << "DONE \n";
			self.lock().get()->createEntity(
				"Test", TextDrawableComponent("", sf::Color::Red), WordComponent("testowe")
			);
		},
		m_self
	);

	auto entity = createEntity("Test", TextDrawableComponent("", sf::Color::Red), WordComponent("slowo"));
}
void MainGameScene::destroy() {}

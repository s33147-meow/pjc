#include "maingame.hpp"
#include "../components/drawablecomponent.hpp"
#include "../entityref.hpp"
#include "../events/click.hpp"

void MainGameScene::create() {
	auto entity = createEntity("Test");
	entity->addComponent<DrawableComponent>(DrawableComponent(sf::Color::Red));

	getEventSystem().registerHandler<ClickEvent>([&entity](const ClickEvent& event) {
		std::cout << "CLICK \n";
		entity->getComponent<DrawableComponent>()->color = sf::Color::Blue;
	});
}
void MainGameScene::destroy() {}

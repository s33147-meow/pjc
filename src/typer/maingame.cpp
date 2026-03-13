#include "maingame.hpp"
#include "../components/drawablecomponent.hpp"
#include "../entityref.hpp"
#include "../events/click.hpp"
#include "../events/tick.hpp"
#include "../game.hpp"
#include "menu.hpp"

void MainGameScene::create() {
	auto entity = createEntity("Test");

	entity->addComponent<DrawableComponent>(DrawableComponent(sf::Color::Red));

	getEventSystem().registerHandler<ClickEvent>([this, entity](const ClickEvent& event) {
		this->game().loadScene<MenuScene>();
	});
}
void MainGameScene::destroy() {}

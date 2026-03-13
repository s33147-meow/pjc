#include "menu.hpp"
#include "../components/drawablecomponent.hpp"
#include "../entityref.hpp"

void MenuScene::create() {
	auto entity = createEntity("Other Test");
	entity->addComponent<DrawableComponent>(DrawableComponent(sf::Color::Cyan));
}
void MenuScene::destroy() {}

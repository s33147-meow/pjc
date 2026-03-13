#include "maingame.hpp"
#include "../components/drawablecomponent.hpp"
#include "../components/textdrawablecomponent.hpp"
#include "../entityref.hpp"
#include "../events/click.hpp"
#include "../events/tick.hpp"
#include "../game.hpp"
#include "menu.hpp"

void MainGameScene::create() {
	auto entity = createEntity("Test");

	entity->addComponent(TextDrawableComponent("Test drawable text"));
}
void MainGameScene::destroy() {}

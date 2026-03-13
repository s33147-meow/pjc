#include "maingame.hpp"
#include "../components/drawablecomponent.hpp"
#include "../components/textdrawablecomponent.hpp"
#include "../components/transformcomponent.hpp"
#include "../entityref.hpp"
#include "../events/click.hpp"
#include "../events/tick.hpp"
#include "../game.hpp"
#include "flyingtransformcomponent.hpp"
#include "menu.hpp"
#include "wordcomponent.hpp"
#include "worddoneevent.hpp"

void MainGameScene::create() {
	eve().registerHandler<WordDoneEvent>(
		[this](const WordDoneEvent& event) { this->makeWord(); }, m_self
	); // m_self has the same lifetime, which is what we care about

	makeWord(); // begin!
}

int wordind = 0;

void MainGameScene::makeWord() {
	auto wordset = game().assman().getText("wordset");
	int ran = wordind++;
	auto word = wordset->at(ran);
	createEntity(
		"word", TextDrawableComponent("", sf::Color::Red), WordComponent(word),
		FlyingTransformComponent(rand() % 600, rand() % 400, 10)
	);
}

void MainGameScene::destroy() {}

#include "textdrawablecomponent.hpp"
#include "../entity.hpp"
#include "../game.hpp"
#include <iostream>

void TextDrawableComponent::initialize() {
	auto font = entity().game().assman().getFont("font");
	m_label = std::make_shared<sf::Text>(*font, text);
}

void TextDrawableComponent::draw(sf::RenderTarget& target) {
	m_label->setString(text);
	target.draw(*m_label);
}

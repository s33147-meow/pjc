#include "textdrawablecomponent.hpp"
#include "../entity.hpp"
#include "../game.hpp"
#include "transformcomponent.hpp"
#include <iostream>

void TextDrawableComponent::initialize() {
	auto font = entity().game().assman().getFont("font");
	m_label = std::make_shared<sf::Text>(*font, text);
}

void TextDrawableComponent::draw(sf::RenderTarget& target) {
	if (auto transform = entity().getComponent<TransformComponent>())
		m_label->setPosition(transform->position());
	m_label->setString(text);
	target.draw(*m_label);
}

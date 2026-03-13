#pragma once

#include "../component.hpp"
#include <SFML/Graphics.hpp>

class DrawableComponent : public Component, public Typed<DrawableComponent> {
	public:
		sf::Color color;
		sf::Vector2i position;
		int sortOrder = 0;

		DrawableComponent(sf::Color color = sf::Color::Black) : color(color) {}

		virtual void draw(sf::RenderTarget& target) = 0;
};
#pragma once

#include "../component.hpp"
#include <SFML/Graphics.hpp>

class DrawableComponent : public Component, public Typed<DrawableComponent> {
	public:
		DrawableComponent(sf::Color color) : color(color) {}
		sf::Color color;
		int sortOrder = 0;

		virtual void draw(sf::RenderTarget& target);
};
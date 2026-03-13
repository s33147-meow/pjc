#pragma once

#include "../component.hpp"
#include <SFML/Graphics.hpp>

class TransformComponent : public Component, public Typed<TransformComponent> {
	public:
		float x, y;
		TransformComponent() {}
		TransformComponent(float x, float y) : x(x), y(y) {}

		inline virtual sf::Vector2f position() { return sf::Vector2f(x, y); }
};
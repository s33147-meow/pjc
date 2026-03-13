#pragma once

#include "../event.hpp"
#include <SFML/Graphics.hpp>

class ClickEvent : public Event {
	public:
		ClickEvent(sf::Vector2i position) : position(position) {}
		sf::Vector2i position;
};
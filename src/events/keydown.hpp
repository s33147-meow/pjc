#pragma once

#include "../event.hpp"

class KeyDownEvent : public Event {
	public:
		sf::Keyboard::Key key;
		KeyDownEvent(sf::Keyboard::Key key) : key(key) {}
};
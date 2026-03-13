#pragma once

#include "../event.hpp"

class KeyUpEvent : public Event {
	public:
		sf::Keyboard::Key key;
		KeyUpEvent(sf::Keyboard::Key key) : key(key) {}
};
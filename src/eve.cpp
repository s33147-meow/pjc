#include "eve.hpp"
#include "events/close.hpp"

#include <functional>
#include <iostream>

void Eve::invokeInternalEvent(const sf::Event& event) {
	if (event.is<sf::Event::Closed>()) {
		this->emit(CloseEvent());
	}
}

void Eve::emit(Event event) { event.m_emmited = this->getTick(); }

long Eve::getTick() { return this->m_tick; }

#include "eve.hpp"
#include "events/close.hpp"

#include <functional>
#include <iostream>

uint16_t Eve::HandlerPtr::m_total = 0;

void Eve::invokeInternalEvent(const sf::Event& event) {
	if (event.is<sf::Event::Closed>()) {
		this->emit(CloseEvent());
	}
}

void Eve::emit(Event event) { event.m_emmited = this->getTick(); }

long Eve::getTick() { return this->m_tick; }

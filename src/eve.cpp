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

void Eve::emit(const Event& event) const {
	TypeHash hash = typeid(event).hash_code();
	std::cout << "Emitting " << typeid(event).name() << "\n";
	if (this->m_handlers.contains(hash)) {
		for (auto handler : this->m_handlers[hash]) {
			this->m_handlerFunctions[handler](event);
		}
	}
}

long Eve::getTick() { return this->m_tick; }

void Eve::unregisterHandler(const Eve::HandlerPtr& ptr) {
	for (auto mapEntry : this->m_handlers) {
		if (mapEntry.second.contains(ptr)) {
			mapEntry.second.extract(ptr);
			this->m_handlerFunctions.erase(ptr);
			return;
		}
	}
	// unsubscribing from non-existant event
	std::abort();
}

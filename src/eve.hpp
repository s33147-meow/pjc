#pragma once
#include "event.hpp"
#include "event_type.hpp"
#include <SFML/Window/Event.hpp>
#include <functional>
#include <iostream>
#include <vector>

class Eve {
	public:
		void invokeInternalEvent(const sf::Event& event);
		void emit(Event event);
		long getTick();

		template <EventType H, typename E = std::function<void(H)>> void registerHandler(E func);
		template <EventType H, typename E = std::function<void(H)>> void unregisterHandler(E func);

	private:
		long m_tick;
};

#include "eve.tpp"
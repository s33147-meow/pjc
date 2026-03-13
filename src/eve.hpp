#pragma once
#include "event.hpp"
#include "event_type.hpp"
#include <SFML/Window/Event.hpp>
#include <functional>
#include <iostream>
#include <map>
#include <set>

class Eve {

	public:
		struct EventPtr {
				void* owner;
				uint16_t index;
		};

		void invokeInternalEvent(const sf::Event& event);
		void emit(Event event);
		long getTick();

		template <EventType H, typename E = std::function<void(const H&)>>
		size_t registerHandler(E func);
		template <EventType H> void unregisterHandler(size_t handler);

	private:
		long m_tick;
		std::map<size_t, std::function<void(const Event&)>> m_handlerFunctions;
		std::map<size_t, std::set<size_t>> m_handlers;
};

#include "eve.tpp"
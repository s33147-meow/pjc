#pragma once

#include <SFML/Window/Event.hpp>
#include <iostream>
#include <vector>

#include "evehandler.hpp"
#include "event.hpp"

class Eve {
   public:
	void invokeInternalEvent(const sf::Event& event);
	void emit(Event event);
	long getTick();

	template <typename H = EveHandler<>>
	void registerHandler(H handler);

	template <typename H = EveHandler<>>
	void unregisterHandler(H handler);

   private:
	long m_tick;
	std::vector<EveHandler<>*> handlers;
};

template <typename H>
inline void Eve::registerHandler(H handler) {
	std::cout << "Register handler for " << handler.handles() << " \n";
}

template <typename H>
inline void Eve::unregisterHandler(H handler) {}

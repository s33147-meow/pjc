#include "eve.hpp"
#include "event.hpp"
#include "event_type.hpp"

template <EventType H, typename E> void Eve::registerHandler(E func) {
	std::cout << "Register " << typeid(func).name() << " to handle " << typeid(H).name() << " \n";
}

template <EventType H, typename E> void Eve::unregisterHandler(E func) {}

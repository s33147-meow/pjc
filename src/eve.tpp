#include "eve.hpp"
#include "event.hpp"
#include "event_type.hpp"
#include "util.hpp"
#include <functional>
#include <map>

template <EventType H, typename E> size_t Eve::registerHandler(E func) {
	auto id = firstMapId(this->m_handlerFunctions);

	this->m_handlerFunctions[id] = [func](const Event& event) {};
	this->m_handlers[typeid(H).hash_code()].insert(id);

	std::cout << "Register " << typeid(func).name() << " to handle " << typeid(H).name() << " \n"
			  << "\t id = " << id << "\n";
	return id;
}

template <EventType H> void Eve::unregisterHandler(size_t handler) {
	if (!this->m_handlerFunctions.contains(handler)) {
		std::abort();
	}

	this->m_handlers[typeid(H).hash_code()].extract(handler);
	this->m_handlerFunctions.erase(handler);
}

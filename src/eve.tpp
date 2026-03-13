#include "eve.hpp"
#include "event.hpp"
#include "event_type.hpp"
#include <functional>
#include <map>

template <EventType EType, EventFunctionHandler<EType> EHandler>
Eve::HandlerPtr Eve::registerHandler(EHandler func, void* owner) {
	auto ptr = Eve::HandlerPtr(owner);

	this->m_handlerFunctions[ptr] = [func](const Event& event) {
		static_cast<std::function<void(const EType&)>>(func)(dynamic_cast<const EType&>(event));
	};
	this->m_handlers[typeid(EType).hash_code()].insert(ptr);

	std::cout << "Register #" << typeid(func).hash_code() << " to handle " << typeid(EType).name()
			  << " \n"
			  << "\t id = " << ptr.str() << "\n";
	return ptr;
}

template <EventType EType, typename T, EventMethodHandler<EType, T> EHandler>
Eve::HandlerPtr Eve::registerHandler(EHandler func, T& obj) {
	return Eve::registerHandler<EType>(
		[&obj, func](const EType& event) { (obj.*func)(event); }, &obj
	);
}

template <EventType H> void Eve::unregisterHandler(const Eve::HandlerPtr& handler) {
	if (!this->m_handlerFunctions.contains(handler)) {
		std::abort();
	}

	this->m_handlers[typeid(H).hash_code()].extract(handler);
	this->m_handlerFunctions.erase(handler);
}

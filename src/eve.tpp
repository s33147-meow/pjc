#include "concepts.hpp"
#include "eve.hpp"
#include "event.hpp"
#include <functional>
#include <map>
#include <memory>

template <EventType EType, EventFunctionHandler<EType> EHandler>
Eve::HandlerPtr Eve::registerHandler(EHandler func, const std::weak_ptr<void>& owner) const {
	auto ptr = Eve::HandlerPtr(owner);

	this->m_handlerFunctions[ptr] = [func](const Event& event) {
		static_cast<std::function<void(const EType&)>>(func)(dynamic_cast<const EType&>(event));
	};
	this->m_handlers[typeid(EType).hash_code()].insert(ptr);

	std::cout << "Register #" << typeid(func).hash_code() << " to handle " << typeid(EType).name() << " \n"
			  << "\t id = " << ptr.str() << "\n";
	return ptr;
}

// TODO: YAGNI
template <EventType EType, typename T, EventMethodHandler<EType, T> EHandler>
Eve::HandlerPtr Eve::registerHandler(EHandler func, const std::shared_ptr<T>& obj) const {
	auto weakObj = std::weak_ptr(obj);

	return Eve::registerHandler<EType>(
		[weakObj, func](const EType& event) {
			if (weakObj.expired())
				throw std::runtime_error("A registered EventHandler was destroyed but not unregistered");
			(*weakObj.lock().*func)(event);
		},
		std::weak_ptr<void>(obj)
	);
}

// TODO: YAGNI
template <EventType EType, typename T, EventMethodHandler<EType, T> EHandler>
Eve::HandlerPtr Eve::registerHandler(EHandler func, const std::weak_ptr<T>& obj) const {
	auto weakObj = obj;

	return Eve::registerHandler<EType>(
		[weakObj, func](const EType& event) {
			if (weakObj.expired())
				throw std::runtime_error("A registered EventHandler was destroyed but not unregistered");
			(*weakObj.lock().*func)(event);
		},
		std::weak_ptr<void>(obj)
	);
}

template <EventType H> void Eve::unregisterHandler(const Eve::HandlerPtr& handler) const {
	if (!this->m_handlerFunctions.contains(handler)) {
		std::abort();
	}

	this->m_handlers[typeid(H).hash_code()].extract(handler);
	this->m_handlerFunctions.erase(handler);

	std::cout << "Unregister from handle " << typeid(H).name() << " \n"
			  << "\t id = " << handler.str() << "\n";
}

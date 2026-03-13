#include "eve.hpp"
#include "events/close.hpp"
#include "events/tick.hpp"

#include <functional>
#include <iostream>

uint16_t Eve::HandlerPtr::m_total = 0;

void Eve::invokeInternalEvent(const sf::Event& event) {
	if (event.is<sf::Event::Closed>()) {
		this->emit(CloseEvent(CloseEvent::CloseReason::External));
	}
}

void Eve::emit(const Event& event) const {
	TypeHash hash = typeid(event).hash_code();
	// std::cout << "Emitting " << typeid(event).name() << "\n";
	event.m_emmited = m_tick;
	if (this->m_handlers.contains(hash)) {
		for (auto handler : this->m_handlers[hash]) {
			this->m_handlerFunctions[handler](event);
		}
	}

	for (auto handler : m_subsystems) {
		if (!handler.expired())
			handler.lock()->emit(event);
	}
}

void Eve::registerSubsystem(std::shared_ptr<Eve> other) {
	auto ptr = std::weak_ptr<Eve>(other);
	auto existing = std::ranges::find_if(this->m_subsystems, [&ptr](auto e1) -> bool {
		return ptr.lock().get() == e1.lock().get();
	});

	if (existing == this->m_subsystems.end()) {
		this->m_subsystems.push_back(ptr);
	} else {
		throw std::runtime_error("Attempted to register a subsystem which has already been registered.");
	}
}

void Eve::unregisterSubsystem(std::shared_ptr<Eve> other) {
	auto ptr = std::weak_ptr<Eve>(other);
	auto existing = std::ranges::find_if(this->m_subsystems, [&ptr](auto e1) -> bool {
		return ptr.lock().get() == e1.lock().get();
	});

	if (existing != this->m_subsystems.end()) {
		this->m_subsystems.erase(existing);
	} else {
		throw std::runtime_error("Attempted to unregister a subsystem which was not registered.");
	}
}

void Eve::nextTick() {
	this->m_tick++;
	emit(TickEvent());
}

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

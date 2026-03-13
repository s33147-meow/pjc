#include "eve.hpp"
#include "events/click.hpp"
#include "events/close.hpp"
#include "events/keydown.hpp"
#include "events/keyup.hpp"
#include "events/tick.hpp"

#include <functional>
#include <iostream>

uint16_t Eve::HandlerPtr::m_total = 0;

void Eve::invokeInternalEvent(const sf::Event& event) {
	if (event.is<sf::Event::Closed>()) {
		emit(CloseEvent(CloseEvent::CloseReason::External));
	} else if (event.is<sf::Event::MouseButtonPressed>()) {
		emit(ClickEvent(event.getIf<sf::Event::MouseButtonPressed>()->position));
	} else if (event.is<sf::Event::KeyPressed>()) {
		emit(KeyDownEvent(event.getIf<sf::Event::KeyPressed>()->code));
	} else if (event.is<sf::Event::KeyReleased>()) {
		emit(KeyUpEvent(event.getIf<sf::Event::KeyReleased>()->code));
	}
}

void Eve::emit(const Event& event) const {
	TypeHash hash = typeid(event).hash_code();
	// std::cout << "Emitting " << typeid(event).name() << "\n";
	event.m_emmited = m_tick;
	if (m_handlers.contains(hash)) {
		auto handlers = m_handlers[hash]; // copy to prevent issues with unregistering
		for (auto handler : handlers) {
			m_handlerFunctions[handler](event);
		}
	}

	for (auto handler : m_subsystems) {
		if (!handler.expired())
			handler.lock()->emit(event);
	}
}

void Eve::registerSubsystem(std::shared_ptr<Eve> other) {
	auto ptr = std::weak_ptr<Eve>(other);
	auto existing =
		std::ranges::find_if(m_subsystems, [&ptr](auto e1) -> bool { return ptr.lock().get() == e1.lock().get(); });

	if (existing == m_subsystems.end()) {
		m_subsystems.push_back(ptr);
	} else {
		throw std::runtime_error("Attempted to register a subsystem which has already been registered.");
	}
}

void Eve::unregisterSubsystem(std::shared_ptr<Eve> other) {
	auto ptr = std::weak_ptr<Eve>(other);
	auto existing =
		std::ranges::find_if(m_subsystems, [&ptr](auto e1) -> bool { return ptr.lock().get() == e1.lock().get(); });

	if (existing != m_subsystems.end()) {
		m_subsystems.erase(existing);
	} else {
		throw std::runtime_error("Attempted to unregister a subsystem which was not registered.");
	}
}

void Eve::nextTick(float delta) {
	m_tick++;
	m_time += delta;
	emit(TickEvent(delta));
}

void Eve::unregisterHandler(const Eve::HandlerPtr& ptr) {
	for (auto mapEntry : m_handlers) {
		if (mapEntry.second.contains(ptr)) {
			mapEntry.second.extract(ptr);
			m_handlerFunctions.erase(ptr);
			return;
		}
	}
	// unsubscribing from non-existant event
	std::abort();
}

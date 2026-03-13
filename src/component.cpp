#include "component.hpp"

void Component::initialize() {}

void Component::start() {}

void Component::frame(float deltaTime) {}

Entity& Component::entity() {
	if (m_self.expired())
		throw std::runtime_error("The scene is not assigned to a Game instance!");
	return *m_self.lock();
}

void Component::destroy() {}

Component::~Component() {}

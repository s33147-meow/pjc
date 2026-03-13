#pragma once

#include "../event.hpp"

class TickEvent : public Event {
	public:
		float deltaTime;
		TickEvent(float delta) : deltaTime(delta) {}
};
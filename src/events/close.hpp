#pragma once

#include "../event.hpp"

class CloseEvent : public Event {
	public:
		enum class CloseReason { Internal, External, Crash };
		CloseReason reason;
		CloseEvent(CloseReason reason) : reason(reason) {}
};
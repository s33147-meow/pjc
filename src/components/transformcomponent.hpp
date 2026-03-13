#pragma once

#include "../component.hpp"

class TransformComponent : public Component, public Typed<TransformComponent> {
	public:
		int x, y;
};
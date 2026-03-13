#pragma once

#include "../component.hpp"

class TransformComponent : public Component, public Typed<TransformComponent> {
	public:
		int x, y;
		TransformComponent() {}
		TransformComponent(int x, int y) : x(x), y(y) {}
};
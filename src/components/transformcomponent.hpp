#pragma once

#include "../component.hpp"

class TransformComponent : public Component {
	public:
		COMPONENT_TYPE(TransformComponent)
		int x, y;
};
#include "testcomponent.hpp"
#include "../entity.hpp"
#include "transformcomponent.hpp"
#include <iostream>

void TestComponent::initialize() { this->m_transform = entity()->getComponent<TransformComponent>(); }

void TestComponent::changePosition(int i, int j) {
	if (m_transform) {
		m_transform->x = i;
		m_transform->y = j;
		std::cout << "changed!\n";
	} else {
		std::cout << "Does not have transform component!\n";
	}
}

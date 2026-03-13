#pragma once
#include "../component.hpp"
#include "../componentref.hpp"
#include "../typed.hpp"
#include "transformcomponent.hpp"

class TestComponent : public Component, public Typed<TestComponent> {
	private:
		ComponentRef<TransformComponent> m_transform;

	public:
		void initialize() override;
		void changePosition(int i, int j);
};
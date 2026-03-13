#pragma once

#include "concepts.hpp"
#include "memory"
#include "typed.hpp"

class Entity;

class Component {
	private:
		std::weak_ptr<Entity> m_self;

	protected:
		std::weak_ptr<Component> m_component;

		virtual void initialize();
		virtual void start();
		virtual void frame(float deltaTime);
		virtual void destroy();

	public:
		Entity& entity();
		virtual ~Component();
		friend Entity;
};

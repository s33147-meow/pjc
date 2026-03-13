#pragma once

#include "concepts.hpp"
#include "entity.hpp"
#include "memory"
#include "typed.hpp"

class Entity;

class Component {
	private:
		std::weak_ptr<Entity> m_self;

	protected:
		virtual void initialize();
		virtual void start();
		virtual void frame();

	public:
		inline Entity* entity() { return m_self.lock().get(); }
		virtual ~Component();
		friend Entity;
};

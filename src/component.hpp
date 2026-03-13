#pragma once

#include "componenttype.hpp"
#include "concepts.hpp"
#include "entity.hpp"
#include "memory"

class Entity;

class Component {
	private:
		std::weak_ptr<Entity> m_self;

	protected:
		virtual void initialize();
		virtual void start();
		virtual void frame();

	public:
		inline std::shared_ptr<Entity> entity() { return m_self.lock(); }
		virtual ~Component();
		friend Entity;
};

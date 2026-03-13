#pragma once

#include "entity.hpp"
#include "memory"

class Entity;

class Component {
	private:
		std::weak_ptr<Entity> m_self;

	public:
		inline std::shared_ptr<Entity> entity() { return m_self.lock(); }
};
#pragma once

#include "concepts.hpp"
#include "entity.hpp"
#include "memory"

#define COMPONENT_TYPE(t)                                                                                              \
	inline TypeHash type() override { return typeid(t).hash_code(); }

class Entity;

class Component {
	private:
		std::weak_ptr<Entity> m_self;

	protected:
		inline virtual TypeHash type() { return typeid(Component).hash_code(); }
		virtual void initialize();
		virtual void start();
		virtual void frame();

	public:
		inline std::shared_ptr<Entity> entity() { return m_self.lock(); }
		virtual ~Component();
		friend Entity;
};

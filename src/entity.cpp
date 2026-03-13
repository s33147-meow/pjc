#include "entity.hpp"

std::shared_ptr<Entity> Entity::create(const std::string& name) {
	auto var = std::make_shared<Entity>();
	var->m_self = var;
	var->m_name = name;
	return var;
}

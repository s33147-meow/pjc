#include "concepts.hpp"
#include "entity.hpp"
#include "iostream"
#include <typeinfo>

template <ComponentType... TComp> void Entity::create(const std::string& name) {
	auto var = std::shared_ptr<Entity>();
	var->addComponents<TComp...>();
}

template <ComponentType FType, ComponentType... TComp> void Entity::addComponents() {
	this->addComponent<FType>();

	// based on:
	// [How to find the length of a parameter
	// pack?](https://stackoverflow.com/questions/2770474/how-to-find-the-length-of-a-parameter-pack)
	if constexpr (sizeof...(TComp) != 0) {
		this->addComponents<TComp...>();
	}
}

template <ComponentType FType, ComponentType... TComp>
void Entity::addComponents(FType component, TComp... components) {
	this->addComponent<FType>(component);
	if constexpr (sizeof...(TComp) != 0) {
		if constexpr (sizeof...(components) != 0) {
			this->addComponents<TComp...>(components...);
		} else {
			this->addComponents<TComp...>();
		}
	}
	// else {
	// 	if constexpr (sizeof...(components) != 0) {
	// 		this->addComponents(components...);
	// 	} else {
	// 		// nothing
	// 	}
	// }
}

template <ComponentType FType> void Entity::addComponent() { addComponent(FType()); }

template <ComponentType FType> void Entity::addComponent(FType component) {
	if (this->hasComponent<FType>())
		throw std::runtime_error("Cannot add two components of the same type to a single entity!");

	if (!component.m_self.expired())
		throw std::runtime_error("Cannot add a different entity's component!");

	auto ptr = std::make_shared<FType>(component);
	this->m_components[typeid(FType).hash_code()] = ptr;
	ptr->m_self = m_self;
	ptr->initialize();
}

template <ComponentType FType> std::optional<std::shared_ptr<FType>> Entity::getComponent() {
	if (this->hasComponent<FType>())
		return std::optional<FType>(this->m_components[typeid(FType).hash_code()]);
	else
		return std::nullopt;
}

template <ComponentType FType> std::optional<std::weak_ptr<FType>> Entity::getComponentWeak() {
	if (auto ptr = this->getComponent<FType>())
		return std::weak_ptr<FType>(ptr);
	else
		return std::nullopt;
}

template <ComponentType FType> bool Entity::hasComponent() {
	return this->m_components.contains(typeid(FType).hash_code());
}

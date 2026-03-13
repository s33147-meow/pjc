#include "componentref.hpp"
#include "concepts.hpp"
#include "entity.hpp"
#include "iostream"
#include <typeinfo>

// template <ComponentType... TComp> std::shared_ptr<Entity> Entity::create(const std::string& name) {
// 	auto var = std::shared_ptr<Entity>();
// 	var->addComponents<TComp...>();
// 	var->m_self = var;
// 	return var;
// }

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
	if constexpr (sizeof...(components) != 0) {
		this->addComponents<TComp...>(components...);
	}
}

template <ComponentType FType> void Entity::addComponent() { addComponent(FType()); }

template <ComponentType FType> void Entity::addComponent(FType component) {
	if (this->hasComponent<FType>())
		throw std::runtime_error("Cannot add two components of the same type to a single entity!");

	if (!component.m_self.expired())
		throw std::runtime_error("Cannot add a different entity's component!");

	auto ptr = std::make_shared<FType>(component);
	this->m_components[FType().type()] = ptr;
	ptr->m_self = m_self;
	ptr->initialize();

	std::cout << "Adding componvent of type " << typeid(FType).name() << " aka " << FType().type() << '\n';
}

template <ComponentType FType> bool Entity::hasComponent() { return this->m_components.contains(FType().type()); }

template <ComponentType FType> ComponentRef<FType> Entity::getComponent() {
	if (this->hasComponent<FType>()) {
		return ComponentRef<FType>(this->m_components[FType().type()]);
	} else {
		return ComponentRef<FType>();
	}
}

template <ComponentType FType> void Entity::removeComponent() {
	if (!this->hasComponent<FType>()) {
		throw std::runtime_error("No component error");
	} else {
		this->m_components[FType().type()].reset();
		this->m_components.erase(FType().type());
	}
}

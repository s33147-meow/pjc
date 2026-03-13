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

template <ComponentType FType, ComponentType... TComp, ComponentType... TCompArr>
void Entity::addComponents(FType component, TCompArr... components) {
	this->addComponent<FType>(component);
	if constexpr (sizeof...(TComp) != 0) {
		if constexpr (sizeof...(components) != 0) {
			this->addComponents<TComp...>(components...);
		} else {
			this->addComponents<TComp...>();
		}
	} else {
		if constexpr (sizeof...(components) != 0) {
			this->addComponents(components...);
		} else {
			// nothing
		}
	}
}

template <ComponentType FType> void Entity::addComponent() {
	std::cout << "Add component " << typeid(FType).name() << '\n'; //
}

template <ComponentType FType> void Entity::addComponent(FType component) {
	std::cout << "Add component (with copy)" << typeid(FType).name() << '\n'; //
}
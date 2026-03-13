#include "component.hpp"
#include "componentref.hpp"
#include "concepts.hpp"
#include "entity.hpp"
#include "iostream"
#include <typeinfo>
#include <vector>

template <ComponentType FType> ComponentRef<FType> Entity::addComponentInternal(FType component) {
	if (this->hasComponent<FType>())
		throw std::runtime_error("Cannot add two components of the same type to a single entity!");

	if (!component.m_self.expired())
		throw std::runtime_error("Cannot add a different entity's component!");

	auto ptr = std::make_shared<FType>(component);
	this->m_components[FType().type()] = ptr;
	ptr->m_self = m_self;

	return ComponentRef<FType>(ptr);
}

template <ComponentType FType, ComponentType... TComp> std::shared_ptr<Entity> Entity::create(const std::string& name) {
	auto ent = Entity::create(name);
	auto list = std::vector<ComponentRef<Component>>();
	ent->addComponentsInternal<FType, TComp...>(list);
	for (auto c : list)
		c->initialize();
	return ent;
}

template <ComponentType FType, ComponentType... TComp>
void Entity::addComponentsInternal(std::vector<ComponentRef<Component>>& list, FType component, TComp... components) {
	list.push_back(ComponentRef<FType>::makeUntyped(this->addComponentInternal<FType>(component)));

	if constexpr (sizeof...(TComp) != 0) {
		this->addComponentsInternal<TComp...>(list, components...);
	}
}

template <ComponentType FType, ComponentType... TComp> //
void Entity::addComponents() {
	auto list = std::vector<ComponentRef<Component>>();

	list.push_back(ComponentRef<FType>::makeUntyped(this->addComponentInternal<FType>(FType())));

	// based on:
	// [How to find the length of a parameter
	// pack?](https://stackoverflow.com/questions/2770474/how-to-find-the-length-of-a-parameter-pack)
	if constexpr (sizeof...(TComp) != 0) {
		this->addComponentsInternal<TComp...>(list);
	}

	for (auto c : list)
		c->initialize();
}

template <ComponentType FType, ComponentType... TComp>
void Entity::addComponents(FType component, TComp... components) {
	auto list = std::vector<ComponentRef<Component>>();

	list.push_back(ComponentRef<FType>::makeUntyped(this->addComponentInternal<FType>(component)));
	if constexpr (sizeof...(components) != 0) {
		this->addComponentsInternal<TComp...>(list, components...);
	}

	for (auto c : list)
		c->initialize();
}

template <ComponentType FType> void Entity::addComponent() { addComponent(FType()); }

template <ComponentType FType> void Entity::addComponent(FType component) {
	auto ptr = this->addComponentInternal<FType>(component);
	ptr->initialize();
	std::cout << "Adding componvent of type " << typeid(FType).name() << " aka " << FType().type() << '\n';
}

template <ComponentType FType> bool Entity::hasComponent() { return this->m_components.contains(FType().type()); }

template <ComponentType FType> ComponentRef<FType> Entity::getComponent() {
	if (this->hasComponent<FType>()) {
		return ComponentRef<FType>::fromUntyped(this->m_components[FType().type()]);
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

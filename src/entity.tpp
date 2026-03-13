#include "component.hpp"
#include "componentref.hpp"
#include "concepts.hpp"
#include "entity.hpp"
#include "iostream"
#include <typeinfo>
#include <vector>

template <ComponentType FType> ComponentRef<FType> Entity::addComponentInternal(FType component) {
	if (hasComponent<FType>())
		throw std::runtime_error("Cannot add two components of the same type to a single entity!");

	if (!component.m_self.expired())
		throw std::runtime_error("Cannot add a different entity's component!");

	auto ptr = std::make_shared<FType>(component);
	m_components[FType::type()] = ptr;
	ptr->m_component = std::weak_ptr<Component>(std::dynamic_pointer_cast<Component>(ptr));
	ptr->m_self = m_self;

	return ComponentRef<FType>(ptr);
}

template <ComponentType FType, ComponentType... TComp>
std::shared_ptr<Entity>
Entity::create(const std::string& name, std::weak_ptr<Scene> scene, FType component, TComp... components) {
	auto ent = Entity::create(name, scene);
	auto list = std::vector<ComponentRef<Component>>();
	ent->addComponentsInternal<FType, TComp...>(list, component, components...);
	for (auto c : list)
		c->initialize();
	return ent;
}

template <ComponentType FType, ComponentType... TComp>
void Entity::addComponentsInternal(std::vector<ComponentRef<Component>>& list, FType component, TComp... components) {
	auto ref = ComponentRef<FType>::makeUntyped(addComponentInternal<FType>(component));
	list.push_back(ref);

	// based on:
	// [How to find the length of a parameter
	// pack?](https://stackoverflow.com/questions/2770474/how-to-find-the-length-of-a-parameter-pack)
	if constexpr (sizeof...(TComp) != 0) {
		addComponentsInternal<TComp...>(list, components...);
	}
}

template <ComponentType FType, ComponentType... TComp>
void Entity::addComponents(FType component, TComp... components) {
	auto list = std::vector<ComponentRef<Component>>();

	addComponentsInternal<FType, TComp...>(list, component, components...);

	for (auto c : list)
		c->initialize();
}

template <ComponentType FType> void Entity::addComponent(FType component) {
	auto ptr = addComponentInternal<FType>(component);
	ptr->initialize();
	std::cout << "Adding componvent of type " << typeid(FType).name() << " aka " << FType::type() << '\n';
}

template <ComponentType FType> bool Entity::hasComponent() { return m_components.contains(FType::type()); }

template <ComponentType FType> ComponentRef<FType> Entity::getComponent() {
	if (hasComponent<FType>()) {
		return ComponentRef<FType>::fromUntyped(m_components[FType::type()]);
	} else {
		return ComponentRef<FType>();
	}
}

template <ComponentType FType> void Entity::removeComponent() {
	if (!hasComponent<FType>()) {
		throw std::runtime_error("No component error");
	} else {
		m_components[FType::type()].reset();
		m_components.erase(FType::type());
	}
}

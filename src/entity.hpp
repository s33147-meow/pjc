#include "concepts.hpp"
#pragma once

#include "component.hpp"
#include "componentref.hpp"
#include <map>
#include <memory>
#include <optional>
#include <typeinfo>

class Entity {

	private:
		std::string m_name;
		std::map<TypeHash, std::shared_ptr<Component>> m_components;
		std::weak_ptr<Entity> m_self;

	public:
		inline std::string name() { return m_name; }
		std::shared_ptr<Entity> static create(const std::string& name);
		// template <ComponentType... TComp> static std::shared_ptr<Entity> create(const std::string& name);

		template <ComponentType FType, ComponentType... TComp> void addComponents();
		template <ComponentType FType, ComponentType... TComp> void addComponents(FType component, TComp... components);
		template <ComponentType FType> void addComponent();
		template <ComponentType FType> void addComponent(FType component);

		template <ComponentType FType> bool hasComponent();

		template <ComponentType FType> ComponentRef<FType> getComponent();

		template <ComponentType FType> void removeComponent();
};

#include "entity.tpp"
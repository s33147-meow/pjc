#include "concepts.hpp"
#pragma once

#include "component.hpp"
#include <map>
#include <memory>
#include <typeinfo>

class Entity {

	private:
		std::string m_name;
		std::map<TypeHash, std::shared_ptr<Component>> m_components;

	public:
		template <ComponentType... TComp> static void create(const std::string& name);
		template <ComponentType FType, ComponentType... TComp> void addComponents();
		template <ComponentType FType, ComponentType... TComp, ComponentType... TCompArr>
		void addComponents(FType component, TCompArr... components);
		template <ComponentType FType> void addComponent();
		template <ComponentType FType> void addComponent(FType component);
};

#include "entity.tpp"
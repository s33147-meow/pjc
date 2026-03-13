#pragma once

#include "component.hpp"
#include "componentref.hpp"
#include "concepts.hpp"
#include "scene.hpp"
#include <map>
#include <memory>
#include <optional>
#include <typeinfo>
#include <vector>

class Game;

class Entity {

	private:
		std::string m_name;
		std::map<TypeHash, std::shared_ptr<Component>>
			m_components; // note: the shared_ptrs here serve basically as unique pointers with a tracked lifetime, that
						  // is, they can be referenced by weak pointers
		std::weak_ptr<Entity> m_self;
		std::weak_ptr<Scene> m_scene;

		template <ComponentType FType> ComponentRef<FType> addComponentInternal(FType component);
		template <ComponentType FType, ComponentType... TComp>
		void addComponentsInternal(std::vector<ComponentRef<Component>>& list, FType component, TComp... components);

	public:
		std::shared_ptr<Entity> static create(const std::string& name);

		inline std::string name() { return m_name; }
		Game& game();
		Scene& scene();

		template <ComponentType FType, ComponentType... TComp>
		static std::shared_ptr<Entity> create(const std::string& name, FType component, TComp... components);

		template <ComponentType FType, ComponentType... TComp> void addComponents(FType component, TComp... components);
		template <ComponentType FType> void addComponent(FType component);

		template <ComponentType FType> bool hasComponent();

		template <ComponentType FType> ComponentRef<FType> getComponent();

		template <ComponentType FType> void removeComponent();
};

#include "entity.tpp"
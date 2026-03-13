#pragma once

#include "component.hpp"
#include "componentref.hpp"
#include "concepts.hpp"
#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <typeinfo>
#include <vector>

class Game;
class Scene;
class EntityRef;

class Entity {

	private:
		std::string m_name;
		std::map<TypeHash, std::shared_ptr<Component>>
			m_components; // note: the shared_ptrs here serve basically as unique pointers with a tracked lifetime, that
						  // is, they can be referenced by weak pointers
		std::weak_ptr<Entity> m_self;
		std::weak_ptr<Scene> m_scene;

		template <ComponentType FType, ComponentType... TComp>
		static std::shared_ptr<Entity>
		create(const std::string& name, std::weak_ptr<Scene> scene, FType component, TComp... components);

		template <ComponentType FType> ComponentRef<FType> addComponentInternal(FType component);
		template <ComponentType FType, ComponentType... TComp>
		void addComponentsInternal(std::vector<ComponentRef<Component>>& list, FType component, TComp... components);

		void start();
		void frame(float deltaTime);
		void destroy();

	public:
		std::shared_ptr<Entity> static create(const std::string& name, std::weak_ptr<Scene> scene);

		inline std::string name() { return m_name; }
		/// @brief Ephemeral reference to the current game
		Game& game();
		/// @brief Ephemeral reference to the current scene
		Scene& scene();

		/// @brief Reference to this entity
		EntityRef ref();

		/// @brief Add several components to the entity and initialize them
		template <ComponentType FType, ComponentType... TComp> void addComponents(FType component, TComp... components);

		/// @brief Add component to the entity and initialize it
		template <ComponentType FType> void addComponent(FType component);

		/// @brief Checks whether this entity contains a component of type T
		template <ComponentType FType> bool hasComponent();

		/// @brief Get reference to the component of type
		template <ComponentType FType> ComponentRef<FType> getComponent();

		/// @brief Remove the component of type
		template <ComponentType FType> void removeComponent();

		friend Scene;
};

#include "entity.tpp"
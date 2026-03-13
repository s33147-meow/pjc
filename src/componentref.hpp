#pragma once

#include "component.hpp"
#include <memory>
#include <optional>

template <GenericComponent CType> class ComponentRef {

	public:
		std::optional<std::weak_ptr<CType>> __component; // needs to be public for generic casts

		ComponentRef() { this->__component = std::nullopt; }
		ComponentRef(const std::shared_ptr<CType>& component) {
			this->__component = std::optional<std::weak_ptr<CType>>(std::weak_ptr<CType>(component));
		}

		/// @brief Create a CType reference from a Component shared_ptr
		static ComponentRef<CType> fromUntypedPtr(const std::shared_ptr<Component>& component) {
			auto ptr = std::static_pointer_cast<CType>(component);
			return ComponentRef<CType>(ptr);
		}

		/// @brief Create a CType reference from a Component reference
		static ComponentRef<CType> fromUntyped(const ComponentRef<Component>& component) {
			auto ptr = std::static_pointer_cast<CType>(component.__component.value().lock());
			return ComponentRef<CType>(ptr);
		}

		/// @brief Create a Component reference from a CType shared_ptr
		static ComponentRef<Component> makeUntypedFromPtr(const std::shared_ptr<CType>& component) {
			auto ptr = std::dynamic_pointer_cast<Component>(component);
			return ComponentRef<Component>(ptr);
		}

		/// @brief Create a Component reference from a CType reference
		static ComponentRef<Component> makeUntyped(const ComponentRef<CType>& component) {
			const auto& ptr = component.__component.value().lock();
			return ComponentRef<CType>::makeUntypedFromPtr(ptr);
		}

		/// @brief Access the component
		CType* operator->() const;

		/// @brief Check if the component reference is valid
		operator bool() const;
};

#include "componentref.tpp"

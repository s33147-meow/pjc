#pragma once

#include "component.hpp"
#include <memory>
#include <optional>

template <ComponentType CType> class ComponentRef {
	private:
		std::optional<std::weak_ptr<CType>> m_component;

	public:
		ComponentRef() { this->m_component = std::nullopt; }
		ComponentRef(std::shared_ptr<Component>& component) {
			this->m_component =
				std::optional<std::weak_ptr<CType>>(std::weak_ptr<CType>(std::static_pointer_cast<CType>(component)));
		}
		CType* operator->() const;
		operator bool() const;
};

#include "componentref.tpp"

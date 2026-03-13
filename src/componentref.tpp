#include "componentref.hpp"

template <ComponentType CType> ComponentRef<CType>::operator bool() const {
	if (this->m_component.has_value()) {
		if ((this->m_component.value()).expired())
			return false;
		else
			return true;
	} else {
		return false;
	}
}

template <ComponentType CType> CType* ComponentRef<CType>::operator->() const {
	if (!this->operator bool()) {
		throw std::runtime_error("Attempted to access a non-existant component");
	}
	return (this->m_component.value()).lock().get();
}

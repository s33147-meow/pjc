#include "componentref.hpp"

template <GenericComponent CType> ComponentRef<CType>::operator bool() const {
	if (this->__component.has_value()) {
		if ((this->__component.value()).expired())
			return false;
		else
			return true;
	} else {
		return false;
	}
}

template <GenericComponent CType> CType* ComponentRef<CType>::operator->() const {
	if (!this->operator bool()) {
		throw std::runtime_error("Attempted to access a non-existant component");
	}
	return (this->__component.value()).lock().get();
}

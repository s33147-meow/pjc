#include "componentref.hpp"

template <GenericComponent CType> ComponentRef<CType>::operator bool() const {
	if (__component.has_value()) {
		if ((__component.value()).expired())
			return false;
		else
			return true;
	} else {
		return false;
	}
}

template <GenericComponent CType> CType* ComponentRef<CType>::operator->() const {
	if (!operator bool()) {
		throw std::runtime_error("Attempted to access a non-existant component");
	}
	return (__component.value()).lock().get();
}

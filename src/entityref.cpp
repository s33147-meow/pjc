#include "entityref.hpp"

EntityRef::operator bool() const {
	if (__entity.has_value()) {
		if ((__entity.value()).expired())
			return false;
		else
			return true;
	} else {
		return false;
	}
}

Entity* EntityRef::operator->() const {
	if (!operator bool()) {
		throw std::runtime_error("Attempted to access a non-existant entity");
	}
	return (__entity.value()).lock().get();
}

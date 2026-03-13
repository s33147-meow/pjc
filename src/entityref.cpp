#include "entityref.hpp"

EntityRef::operator bool() const {
	if (this->__entity.has_value()) {
		if ((this->__entity.value()).expired())
			return false;
		else
			return true;
	} else {
		return false;
	}
}

Entity* EntityRef::operator->() const {
	if (!this->operator bool()) {
		throw std::runtime_error("Attempted to access a non-existant entity");
	}
	return (this->__entity.value()).lock().get();
}

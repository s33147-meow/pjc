#include "assref.hpp"

template <typename T> AssRef<T>::operator bool() const {
	if (__asset.has_value()) {
		if ((__asset.value()).expired())
			return false;
		else
			return true;
	} else {
		return false;
	}
}

template <typename T> T* AssRef<T>::operator->() const {
	if (!operator bool()) {
		throw std::runtime_error("Attempted to access a non-existant asset");
	}
	return (__asset.value()).lock().get();
}

template <typename T> T& AssRef<T>::operator*() const {
	if (!operator bool()) {
		throw std::runtime_error("Attempted to dereference a non-existent asset");
	}
	return *(__asset.value()).lock();
}
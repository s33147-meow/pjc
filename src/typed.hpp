#include "concepts.hpp"

#pragma once

template <typename T> class Typed {
	public:
		static inline TypeHash type() { return typeid(T).hash_code(); }
};
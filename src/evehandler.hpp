#pragma once
#include <typeinfo>

#include "eve.hpp"
#include "event.hpp"

class Eve;

template <typename T = Event>
class EveHandler {
   public:
	inline int handles() { return typeid(T).hash_code(); }

   protected:
	virtual void handle(const T& event) = 0;

	friend Eve;
};
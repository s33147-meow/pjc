#pragma once
#include <typeinfo>

#include "eve.hpp"

class Eve;

class Event {
   public:
	inline int id() { return typeid(this).hash_code(); }
	inline long emitted() { return m_emmited; };

   protected:
	long m_emmited = 0;

	friend Eve;
};
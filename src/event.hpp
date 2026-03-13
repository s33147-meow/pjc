#pragma once
#include "eve.hpp"
#include <typeinfo>

class Eve;

class Event {

	public:
		virtual inline int id() { return typeid(this).hash_code(); }
		inline long emitted() { return m_emmited; };

	protected:
		mutable long m_emmited = 0;

		friend Eve;
};

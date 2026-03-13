#pragma once
#include <type_traits>
#include <typeinfo>

class Event;

template <typename T>
concept EventType = std::is_base_of<Event, T>::value;

#pragma once
#include <cstddef>
#include <type_traits>
#include <typeinfo>

class Event;
class Component;

template <typename T>
concept ComponentType = std::is_base_of<Component, T>::value;

template <typename T>
concept EventType = std::is_base_of<Event, T>::value;

template <typename EFunction, typename EType>
concept EventFunctionHandler = requires(EFunction f, const EType& event) {
	{ f(event) };
};

template <typename EFunction, typename EType, typename EObj>
concept EventMethodHandler = requires(EFunction t, const EType& event, EObj& obj) {
	{ (obj.*t)(event) };
};

typedef size_t TypeHash;

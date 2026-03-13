#pragma once
#include <concepts>
#include <cstddef>
#include <type_traits>
#include <typeinfo>

class Event;
class Component;
class Scene;

typedef size_t TypeHash;

template <typename T>
concept SceneType = std::is_base_of<Scene, T>::value;

template <typename T>
concept GenericComponent = std::is_base_of<Component, T>::value;

template <typename T>
concept ComponentType = std::is_base_of<Component, T>::value && requires(T obj) {
	{ obj.type() } -> std::convertible_to<TypeHash>;
};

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

#pragma once

#include <memory>
#include <optional>

template <typename T> class AssRef {
	public:
		std::optional<std::weak_ptr<T>> __asset;

		AssRef() : __asset(std::nullopt) {}
		AssRef(const std::shared_ptr<T>& asset) : __asset(std::optional<std::weak_ptr<T>>(std::weak_ptr<T>(asset))) {}

		/// @brief Access the entity
		T* operator->() const;

		T& operator*() const;

		/// @brief Check if the entity reference is valid
		operator bool() const;
};

#include "assref.tpp"
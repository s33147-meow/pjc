#pragma once

#include <memory>
#include <optional>
class Entity;

class EntityRef {
	public:
		std::optional<std::weak_ptr<Entity>> __entity;

		EntityRef() : __entity(std::nullopt) {}
		EntityRef(const std::shared_ptr<Entity>& entity)
			: __entity(std::optional<std::weak_ptr<Entity>>(std::weak_ptr<Entity>(entity))) {}

		/// @brief Access the entity
		Entity* operator->() const;

		/// @brief Check if the entity reference is valid
		operator bool() const;
};
#pragma once
#include "event.hpp"
#include "event_type.hpp"
#include <SFML/Window/Event.hpp>
#include <format>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <set>

class Eve {

	public:
		struct HandlerPtr {
				std::weak_ptr<void> owner;
				uint16_t index;

				inline std::string str() {
					return std::format("{}:{}", owner.expired() ? nullptr : owner.lock().get(), index);
				}
				inline bool operator<(const HandlerPtr& a) const {
					if (owner.expired())
						return index > a.index;
					return (size_t)owner.lock().get() - index > (size_t)a.owner.lock().get() - a.index;
				}
				// inline bool operator==(const HandlerPtr& a) const {
				// 	return owner == a.owner && index == a.index;
				// }

			private:
				inline HandlerPtr(std::weak_ptr<void> objPtr) {
					owner = objPtr;
					index = m_total++;
				}
				static uint16_t m_total;
				friend Eve;
		};

		void invokeInternalEvent(const sf::Event& event);
		void emit(const Event& event) const;
		long getTick();

		template <EventType EType, EventFunctionHandler<EType> EHandler>
		Eve::HandlerPtr registerHandler(EHandler func, const std::weak_ptr<void>& obj = std::weak_ptr<void>()) const;

		template <EventType EType, typename T, EventMethodHandler<EType, T> EHandler>
		Eve::HandlerPtr registerHandler(EHandler func, const std::shared_ptr<T>& obj) const;

		template <EventType H> void unregisterHandler(const Eve::HandlerPtr& handler) const;

		void unregisterHandler(const Eve::HandlerPtr& handler);

	private:
		long m_tick;
		mutable std::map<HandlerPtr, std::function<void(const Event&)>> m_handlerFunctions;
		mutable std::map<TypeHash, std::set<HandlerPtr>> m_handlers;
};

#include "eve.tpp"
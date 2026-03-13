#pragma once
#include "event.hpp"
#include "event_type.hpp"
#include <SFML/Window/Event.hpp>
#include <format>
#include <functional>
#include <iostream>
#include <map>
#include <set>

class Eve {

	public:
		struct HandlerPtr {
				void* owner;
				uint16_t index;

				inline std::string str() { return std::format("{}:{}", owner, index); }
				inline bool operator<(const HandlerPtr& a) const {
					return (size_t)owner - index > (size_t)a.owner - a.index;
				}
				inline bool operator==(const HandlerPtr& a) const {
					return owner == a.owner && index == a.index;
				}

			private:
				inline HandlerPtr(void* o) {
					owner = o;
					index = m_total++;
				}
				static uint16_t m_total;
				friend Eve;
		};

		void invokeInternalEvent(const sf::Event& event);
		void emit(const Event& event);
		long getTick();

		template <EventType EType, EventFunctionHandler<EType> EHandler>
		Eve::HandlerPtr registerHandler(EHandler func, void* owner = nullptr);

		template <EventType EType, typename T, EventMethodHandler<EType, T> EHandler>
		Eve::HandlerPtr registerHandler(EHandler func, T& obj);

		template <EventType H> void unregisterHandler(const Eve::HandlerPtr& handler);

		void unregisterHandler(const Eve::HandlerPtr& handler);

	private:
		long m_tick;
		std::map<HandlerPtr, std::function<void(const Event&)>> m_handlerFunctions;
		std::map<TypeHash, std::set<HandlerPtr>> m_handlers;
};

#include "eve.tpp"
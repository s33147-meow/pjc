#pragma once
#include "concepts.hpp"
#include "event.hpp"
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

				inline std::string str() const {
					return std::format("{}:{}", owner.expired() ? nullptr : owner.lock().get(), index);
				}
				inline bool operator<(const HandlerPtr& a) const {
					if (owner.expired())
						return index > a.index;
					return (size_t)owner.lock().get() - index > (size_t)a.owner.lock().get() - a.index;
				}

				inline HandlerPtr() {
					owner = std::weak_ptr<void>();
					index = 0;
				}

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
		inline long tick() const { return m_tick; };
		inline double time() const { return m_time; };

		template <EventType EType, EventFunctionHandler<EType> EHandler>
		Eve::HandlerPtr registerHandler(EHandler func, const std::weak_ptr<void>& obj = std::weak_ptr<void>()) const;

		template <EventType EType, typename T, EventMethodHandler<EType, T> EHandler>
		Eve::HandlerPtr registerHandler(EHandler func, const std::shared_ptr<T>& obj) const;

		template <EventType EType, typename T, EventMethodHandler<EType, T> EHandler>
		Eve::HandlerPtr registerHandler(EHandler func, const std::weak_ptr<T>& obj) const;

		template <EventType H> void unregisterHandler(const Eve::HandlerPtr& handler) const;

		void unregisterHandler(const Eve::HandlerPtr& handler);

	private:
		void registerSubsystem(std::shared_ptr<Eve> other);
		void unregisterSubsystem(std::shared_ptr<Eve> other);
		void nextTick(float delta);

		long m_tick = 0;
		double m_time = 0;
		std::vector<std::weak_ptr<Eve>> m_subsystems;

		mutable std::map<HandlerPtr, std::function<void(const Event&)>> m_handlerFunctions;
		mutable std::map<TypeHash, std::set<HandlerPtr>> m_handlers;

		friend class Game;
};

#include "eve.tpp"
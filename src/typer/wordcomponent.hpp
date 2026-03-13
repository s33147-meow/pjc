#pragma once

#include "../component.hpp"
#include "../componentref.hpp"
#include "../components/textdrawablecomponent.hpp"
#include "../events/keydown.hpp"
#include "../events/keyup.hpp"

class WordComponent : public Component, public Typed<WordComponent> {
	private:
		ComponentRef<TextDrawableComponent> m_renderer;

		void onKeyDown(const KeyDownEvent& event);
		void typeLetter();

	public:
		std::string word;

		WordComponent(const std::string& word) : word(word) {}

		void initialize() override;
		void frame() override;
};

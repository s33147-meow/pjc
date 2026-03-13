#include "wordcomponent.hpp"
#include "../components/textdrawablecomponent.hpp"
#include "../entity.hpp"
#include "../events/keydown.hpp"
#include "../events/keyup.hpp"
#include "../scene.hpp"
#include "worddoneevent.hpp"

void WordComponent::onKeyDown(const KeyDownEvent& event) {
	if (event.key > sf::Keyboard::Key::A && event.key < sf::Keyboard::Key::Z) {
		if (word.length() <= 0) {
			entity().scene().eve().emit(WordDoneEvent());
		}

		char code = ((int)event.key) + 'A';

		if (code == std::toupper(word[0])) {
			typeLetter();
		}
	}
}

void WordComponent::typeLetter() {

	word = word.substr(1);
	// while (word.length() > 0 && word[0] == ' ') {
	// 	word = word.substr(1);
	// }
}

void WordComponent::initialize() {
	m_renderer = entity().getComponent<TextDrawableComponent>();
	entity().scene().eve().registerHandler<KeyDownEvent>(
		&WordComponent::onKeyDown,
		std::dynamic_pointer_cast<WordComponent>(m_component.lock()
		) // this part is ugly as hell, this was a TODO essentially
	);
}

void WordComponent::frame() {
	if (m_renderer)
		m_renderer->text = word;
}

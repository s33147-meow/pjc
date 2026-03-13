#include "wordcomponent.hpp"
#include "../components/textdrawablecomponent.hpp"
#include "../entity.hpp"
#include "../events/keydown.hpp"
#include "../events/keyup.hpp"
#include "../scene.hpp"
#include "flyingtransformcomponent.hpp"
#include "worddoneevent.hpp"

void WordComponent::onKeyDown(const KeyDownEvent& event) {
	if (event.key >= sf::Keyboard::Key::A && event.key <= sf::Keyboard::Key::Z) {

		char code = ((int)event.key) + 'A';

		if (code == std::toupper(word[0])) {
			typeLetter();
		}
		if (word.length() <= 0) {
			entity().scene().eve().emit(WordDoneEvent());
			entity().scene().destroyEntity(entity().ref());
		}
	}
}

void WordComponent::typeLetter() {

	word = word.substr(1);
	entity().getComponent<FlyingTransformComponent>()->shake(0.1f);
	// while (word.length() > 0 && word[0] == ' ') {
	// 	word = word.substr(1);
	// }
}

void WordComponent::initialize() {
	m_renderer = entity().getComponent<TextDrawableComponent>();
	m_keydownEvent = entity().scene().eve().registerHandler<KeyDownEvent>(
		&WordComponent::onKeyDown,
		std::dynamic_pointer_cast<WordComponent>(m_component.lock()
		) // this part is ugly as hell, this was a TODO essentially. Eve should have the concept of components and use
		  // component refs.
	);
}

void WordComponent::frame(float deltaTime) {
	if (m_renderer)
		m_renderer->text = word;
}

void WordComponent::destroy() { entity().scene().eve().unregisterHandler<KeyDownEvent>(m_keydownEvent); }

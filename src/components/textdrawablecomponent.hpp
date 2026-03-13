#include "drawablecomponent.hpp"
#include <SFML/Graphics.hpp>
#include <string>

class TextDrawableComponent : public DrawableComponent {
	private:
		std::unique_ptr<sf::Text> m_label;

	public:
		std::string text;

		TextDrawableComponent(const std::string& text, sf::Color color = sf::Color::Black)
			: text(text), DrawableComponent(color) {}

		virtual void draw(sf::RenderTarget& target);
};
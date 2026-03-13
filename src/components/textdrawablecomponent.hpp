#pragma once
#include "drawablecomponent.hpp"
#include <SFML/Graphics.hpp>
#include <string>

class TextDrawableComponent : public DrawableComponent {
	private:
		std::shared_ptr<sf::Text> m_label; // components require to be copiable - this is a dumb limitation

	public:
		std::string text;

		TextDrawableComponent(const std::string& text = "", sf::Color color = sf::Color::Black)
			: text(text), DrawableComponent(color) {}

		void initialize() override;
		virtual void draw(sf::RenderTarget& target) override;
};
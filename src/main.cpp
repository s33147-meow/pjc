#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>

#include <filesystem>


namespace fs = std::filesystem;

int main(int, char**) {
	sf::RenderWindow window = sf::RenderWindow(sf::VideoMode({ 512,512 }), "My Window", sf::Style::Titlebar);

	auto rectShape = sf::RectangleShape({ 512,512 });
	rectShape.setFillColor(sf::Color::Green);
	rectShape.setTextureRect(sf::IntRect({ 0,0 }, { 1,1 }));


	if (!sf::Shader::isAvailable()) return 1;

	auto shader = sf::Shader(fs::path("/home/bajtix/Projects/pjc-proj/res/test.frag"), sf::Shader::Type::Fragment);

	float values[] = {
		0,0,0,0,0, //
		0,0,1,0,0, //
		0,1,1,1,0, //
		0,0,1,0,0, //
		0,0,0,0,0 //
	};

	if (!shader.isAvailable()) return 1;

	auto tex = sf::Texture(fs::path("/home/bajtix/Projects/pjc-proj/res/test-tilemap.png"));




	shader.setUniform("texture", tex);
	while (window.isOpen()) {
		while (const std::optional event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>())	window.close();
		}

		shader.setUniformArray("bytemap", (const float*)values, 25);

		window.clear(sf::Color::White);

		window.draw(rectShape, &shader);
		window.display();
	}

}

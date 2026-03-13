#include <filesystem>
#include <SFML/Graphics.hpp>


class Test : public sf::Drawable {
public:
	Test(int width, int height, sf::Texture texture) {
		this->m_width = width;
		this->m_height = height;
		this->m_texture = texture;

		this->m_vertices = sf::VertexArray(sf::PrimitiveType::Triangles, 6 * width * height);

		for (int i = 0; i < width; i++) {
			for (int j = 0; j < height; j++) {
				int id = getTileIndex(i, j) * 6;
				m_vertices[id + 0].position = { 64 * i,64 * j };
				m_vertices[id + 1].position = { 64 * i, j * 64 + 64 };
				m_vertices[id + 2].position = { 64 * i + 64, 64 * j + 64 };
				m_vertices[id + 3].position = { 64 * i + 64 ,64 * j + 64 };
				m_vertices[id + 4].position = { 64 * i + 64, 64 * j };
				m_vertices[id + 5].position = { 64 * i,64 * j };
			}
		}
	}

	void setTile(int x, int y, int t) {
		int id = this->getTileIndex(x, y) * 6;
		m_vertices[id + 0].texCoords = { 0,0 };
		m_vertices[id + 1].texCoords = { 0,16 };
		m_vertices[id + 2].texCoords = { 16,16 };
		m_vertices[id + 3].texCoords = { 16,16 };
		m_vertices[id + 4].texCoords = { 16,0 };
		m_vertices[id + 5].texCoords = { 0,0 };
	}
private:
	sf::VertexArray m_vertices;
	sf::Texture m_texture;
	int m_width;
	int m_height;

	inline int getTileIndex(int x, int y) const {
		return (x * m_height + y);
	}

	void draw(sf::RenderTarget& target, sf::RenderStates states) const override {
		states.texture = &m_texture;
		target.draw(m_vertices, states);
	}
};


int main(int, char**) {
	auto window = sf::RenderWindow(sf::VideoMode({ 800,600 }), "gaem", sf::Style::Titlebar);

	auto testEntity = Test(4, 4, sf::Texture(std::filesystem::path("/home/bajtix/Projects/pjc-proj/res/test-tilemap.png")));

	while (window.isOpen()) {
		while (auto event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) window.close();
			if (event->is<sf::Event::MouseButtonPressed>()) testEntity.setTile(1, 1, 1);
		}

		window.clear();
		window.draw(testEntity);
		window.display();
	}
}

#include "assman.hpp"
#include <iostream>

AssRef<sf::Font> AssMan::getFont(const std::string& name) {
	if (m_fonts.contains(name)) {
		return AssRef(m_fonts[name]);
	} else { // try loading. if failed - null
		auto path = getAssetPath(name, "ttf");
		sf::Font font;
		if (!font.openFromFile(path)) {
			std::cout << "Failed to load texture: " << path << " \n";
			return AssRef<sf::Font>();
		}

		m_fonts[name] = std::make_shared<sf::Font>(font);
		return AssRef(m_fonts[name]);
	}
}

AssRef<sf::Texture> AssMan::getTexture(const std::string& name) {
	if (m_textures.contains(name)) {
		return AssRef(m_textures[name]);
	} else { // try loading. if failed - null
		auto path = getAssetPath(name, "ttf");
		sf::Texture tex;
		if (!tex.loadFromFile(path)) {
			std::cout << "Failed to load texture: " << path << " \n";
			return AssRef<sf::Texture>();
		}

		m_textures[name] = std::make_shared<sf::Texture>(tex);
		return AssRef(m_textures[name]);
	}
}

std::filesystem::path AssMan::getAssetPath(const std::string& name, const std::string& type) {
	std::filesystem::path path;

	if (std::getenv("PTSE_ASSETS") != NULL) {
		path = std::filesystem::canonical(std::getenv("PTSE_ASSETS"));
	} else {
		path = std::filesystem::absolute(".");
	}
	path += "/";
	path += std::filesystem::path(type);
	path += "/";
	path += std::filesystem::path(name);
	path = path.replace_extension(type);

	return path;
}

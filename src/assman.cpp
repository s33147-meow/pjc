#include "assman.hpp"
#include <fstream>
#include <iostream>

AssRef<sf::Font> AssMan::getFont(const std::string& name) {
	if (m_fonts.contains(name)) {
		return AssRef(m_fonts[name]);
	} else { // try loading. if failed - null
		auto path = getAssetPath(name, "ttf");
		sf::Font font;
		if (!font.openFromFile(path)) {
			std::cout << "Failed to load font: " << path << " \n";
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

AssRef<std::vector<std::string>> AssMan::getText(const std::string& name) {
	if (m_texts.contains(name)) {
		return AssRef(m_texts[name]);
	} else {
		auto path = getAssetPath(name, "txt");
		auto text = std::vector<std::string>();
		auto stream = std::ifstream(path, std::ios::in);
		if (!stream) {
			std::cout << "Failed to load text: " << path << " \n";
			return AssRef<std::vector<std::string>>();
		}
		auto line = std::string();
		while (std::getline(stream, line))
			text.push_back(line);

		m_texts[name] = std::make_shared<std::vector<std::string>>(text);
		return AssRef(m_texts[name]);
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

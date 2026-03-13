#pragma once

#include "assref.hpp"
#include <SFML/Graphics.hpp>
#include <filesystem>
#include <map>
#include <string>

class AssMan {
	private:
		std::map<std::string, std::shared_ptr<sf::Font>> m_fonts;
		std::map<std::string, std::shared_ptr<sf::Texture>> m_textures;

	public:
		AssRef<sf::Font> getFont(const std::string& name);
		AssRef<sf::Texture> getTexture(const std::string& name);
		std::filesystem::path getAssetPath(const std::string& name, const std::string& type);
};
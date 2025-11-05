#pragma once

#include <SFML/Graphics.hpp>
#include <map>
#include <string>

class TextureManager
{
public:
	TextureManager();

	void add(const std::string& key, const std::string& filePath);
	sf::Texture* get(const std::string& key);
	void erase(const std::string& key);

private:
	std::map<std::string, sf::Texture> texMap;
};
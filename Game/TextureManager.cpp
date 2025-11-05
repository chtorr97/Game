#include "TextureManager.h"

TextureManager::TextureManager()
{
}

void TextureManager::add(const std::string& key, const std::string& filePath)
{
	sf::Texture tex;
	tex.loadFromFile(filePath);
	texMap[key] = tex;
}

sf::Texture* TextureManager::get(const std::string& key)
{
	return &texMap[key];
}

void TextureManager::erase(const std::string& key)
{
	texMap.erase(key);
}
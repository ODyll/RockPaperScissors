#pragma once
#include "renderer.hpp"
#include <vector>
#include <SFML/Graphics.hpp>

class Map
{
public:
	Map(float cellSize);
	void Draw();
	void CreateFromImage(const sf::Image& image);

	sf::Texture mudTexture;
	sf::Texture stoneTexture;

	std::vector<std::vector<int>> grid;
	std::vector<sf::Sprite> tiles;
	std::vector<sf::Vector2f> cameraPoints;
	float cellSize;
	bool isSolid(sf::Vector2f pixelPosition) const;
};

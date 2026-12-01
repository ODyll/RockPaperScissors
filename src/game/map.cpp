#include "map.hpp"
#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>

Map::Map(float cellSize) : cellSize(cellSize), grid()
{
    if (!mapTexture.loadFromFile("resources/Game/MudBlock.png"))
    {
        std::cout << "Failed to load sprite";
        return;
    }
}

void Map::CreateFromImage(const sf::Image& image)
{
    grid = std::vector<std::vector<int>>(image.getSize().x, std::vector<int>(image.getSize().y, 0));
    cameraPoints.clear();

    for (size_t x = 0; x < grid.size(); x++)
    {
        for (size_t y = 0; y < grid[x].size(); y++)
        {
            sf::Color pixelColour = image.getPixel(x, y);
            if (pixelColour == sf::Color::Black || pixelColour == sf::Color::Blue)
            {
                grid[x][y] = 1;
            }

            // Camera now handled in gameloop
            // if (pixelColour == sf::Color::Blue || pixelColour == sf::Color::Red)
            //  
            //     cameraPoints.push_back({cellSize * x + cellSize / 2.f, cellSize * y + cellSize / 2.f});
            // }
        }
    }


}

void Map::Draw()
{
    tiles.clear();

    for (size_t x = 0; x < grid.size(); x++)
    {
        for (size_t y = 0; y < grid[x].size(); y++)
        {
            if (grid[x][y]) {
                sf::Sprite tile(mapTexture);

                tile.setOrigin(
                    mapTexture.getSize().x / 2.f,
                    mapTexture.getSize().y / 2.f
                );

                tile.setPosition(
                    cellSize * x + cellSize / 2.f,
                    cellSize * y + cellSize / 2.f
                );

                tile.setScale(
                    cellSize / mapTexture.getSize().x,
                    cellSize / mapTexture.getSize().y
                );

                tiles.push_back(tile);
            }
        }
    }

    for (auto& tile : tiles) {
        Renderer::queue(&tile);
    }
}

bool Map::isSolid(sf::Vector2f pixelPosition) const {
    if (pixelPosition.x < 0.f || pixelPosition.y < 0.f) {
        return true;
    }
    int x = pixelPosition.x / cellSize;
    int y = pixelPosition.y / cellSize;

    return grid[x][y];
}

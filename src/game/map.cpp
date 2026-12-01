#include "map.hpp"
#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
#include "game_parameters.hpp"

Map::Map(float cellSize) : cellSize(cellSize), grid()
{
    if (!mudTexture.loadFromFile("resources/Game/MudBlock.png"))
    {
        std::cout << "Failed to load texture";
        return;
    }

    if (!stoneTexture.loadFromFile("resources/block.png"))
    {
        std::cout << "Failed to load texture";
        return;
    }
}

void Map::CreateFromImage(const sf::Image& image)
{
    grid = std::vector<std::vector<int>>(image.getSize().x, std::vector<int>(image.getSize().y, 0));
    cameraPoints.clear();

    // Used for debugging
    int yellowCount = 0;
    int blackCount = 0;
    int blueCount = 0;

    for (size_t x = 0; x < grid.size(); x++)
    {
        for (size_t y = 0; y < grid[x].size(); y++)
        {
            sf::Color pixelColour = image.getPixel(x, y);
            if (pixelColour == sf::Color::Black)
            {
                grid[x][y] = 2;

                if (Parameters::debug) {
                    blackCount++;
                }
            }

            if (pixelColour == sf::Color::Blue) {
                grid[x][y] = 1;

                if (Parameters::debug) {
                    blueCount++;
                }
            }

            if (Parameters::debug) {
                std::cout << "Black Count: " << blackCount << "\nBlue Count: " << blueCount << '\n';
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
                int pixel  = grid[x][y];

                const sf::Texture* texture = &mudTexture;

                if (pixel == 1) {
                    texture = &mudTexture;
                } else if (pixel == 2) {
                    texture = &stoneTexture;
                }

                sf::Sprite tile(*texture);

                tile.setOrigin(
                    texture->getSize().x / 2.f,
                    texture->getSize().y / 2.f
                );

                tile.setPosition(
                    cellSize * x + cellSize / 2.f,
                    cellSize * y + cellSize / 2.f
                );

                tile.setScale(
                    cellSize / texture->getSize().x,
                    cellSize / texture->getSize().y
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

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

    if (!mossTexture.loadFromFile("resources/TestBlock.png")) {
        std::cout << "Failed to load texture";
        return;
    }

    if (!platformTopTile.loadFromFile("resources/Game/TestTopTile.png")) {
        std::cout << "Failed to load texture";
        return;
    }

    if (!bottomTile.loadFromFile("resources/Game/bottomTile.png")) {
        std::cout << "Failed to load texture";
        return;
    }

    if (!grassTop.loadFromFile("resources/Game/grassTop.png")) {
        std::cout << "Failed to load texture";
        return;
    }

    if (!flowerTexture.loadFromFile("resources/Game/weirdFlower.png")) {
        std::cout << "Failed to load texture";
        return;
    }

    if (!hangingRandomness.loadFromFile("resources/Game/random.png")) {
        std::cout << "Failed to load texture";
        return;
    }
}

void Map::CreateFromImage(const sf::Image& image)
{
    grid = std::vector<std::vector<int>>(image.getSize().x, std::vector<int>(image.getSize().y, 0));
    cameraPoints.clear();

    // Used for debugging
    int redCount = 0;
    int blackCount = 0;
    int blueCount = 0;
    int greenCount = 0;
    int cyanCount = 0;

    for (size_t x = 0; x < grid.size(); x++)
    {
        for (size_t y = 0; y < grid[x].size(); y++)
        {
            sf::Color pixelColour = image.getPixel(x, y);
            if (pixelColour == sf::Color::Black)
            {
                grid[x][y] = 2;
            }

            if (pixelColour == sf::Color::Blue) {
                grid[x][y] = 1;
            }

            if (Parameters::doors) {
                if (pixelColour == sf::Color::Green) {
                    grid[x][y] = 3;
                }
            }

            if (pixelColour == sf::Color::Red) {
                grid[x][y] = 4;
            }

            // Check for background tiles -> all cyan colour
            if (pixelColour == sf::Color::Cyan || pixelColour == sf::Color::Yellow || pixelColour == sf::Color::Magenta) {
                grid[x][y] = 0;
                const sf::Texture* texture;

                if (pixelColour == sf::Color::Cyan) {
                    texture = &grassTop;
                }
                if (pixelColour == sf::Color::Yellow) {
                    texture = &hangingRandomness;
                }
                if (pixelColour == sf::Color::Magenta) {
                    texture = &flowerTexture;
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

                bgTiles.push_back(tile);

                if (Parameters::debug) {
                    cyanCount++;
                }
            }

            if (Parameters::debug) {
                std::cout << "Black Count: " << blackCount << "\nBlue Count: " << blueCount << "\nGreen Count: " << greenCount << "\nRed Count: " << redCount << "\nCyan Count: " << cyanCount << '\n';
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
                    texture = &stoneTexture;
                } else if (pixel == 2) {
                    texture = &mossTexture;
                } else if (pixel == 3) {
                    texture = &mudTexture;
                } else if (pixel == 4) {
                    texture = &platformTopTile;
                }
                // } else if (pixel == 5) {
                //     texture = &flowerTexture;
                // }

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
    // Queue background tiles first
    for (auto& tile : bgTiles) {
        Renderer::queue(&tile);
    }

    for (auto& tile : tiles) {
        Renderer::queue(&tile);
    }
}

bool Map::isSolid(sf::Vector2f pixelPosition) const {
    int x = pixelPosition.x / cellSize;
    int y = pixelPosition.y / cellSize;
    return grid[x][y] && grid[x][y] <= 3;
}

bool Map::isSemiSolid(sf::Vector2f pixelPosition) const {
    int x = pixelPosition.x / cellSize;
    int y = pixelPosition.y / cellSize;

    return grid[x][y] == 4;
}

float Map::getCellSize() const {
    return cellSize;
}

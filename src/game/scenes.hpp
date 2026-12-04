#pragma once
#include "game_system.hpp"
#include "map.hpp"
#include "camera.hpp"
#include "graphics_cmps.hpp"
#include "game_parameters.hpp"
#include "entities.hpp"
#include "hud.hpp"
#include <vector>

class Enemy;
using param = Parameters;

class MenuScene : public Scene {
public:
    MenuScene() = default;
    void update(const float& dt) override;
    void render() override;
    void load() override;
    void unload() override;

private:
    std::shared_ptr<sf::Font> font;
    // std::shared_ptr<sf::Font> subFont;
    std::shared_ptr<TextComponent> title;
    // std::shared_ptr<TextComponent> options;
    std::shared_ptr<sf::Texture> bgTexture;
    std::shared_ptr<SpriteComponent> bgSprite;
};

class EndingScene : public Scene {
public:
    EndingScene(std::shared_ptr<Player> player);
    void update(const float& dt) override;
    void render() override;
    void load() override;
    void unload() override;

private:
    std::shared_ptr<sf::Font> font;
    // std::shared_ptr<sf::Font> subFont;
    std::shared_ptr<TextComponent> title;
    // std::shared_ptr<TextComponent> options;
    int pScore = 0;
};

class PlayScene : public Scene {
public:
    PlayScene() : _map(param::cell_size) {}

    void update(const float& dt) override;
    void render() override;
    void load() override;
    void unload() override;

private:
    std::shared_ptr<Player> player;
    std::shared_ptr<sf::Texture> player_texture;
    std::shared_ptr<sf::Texture> rock_texture;
    std::shared_ptr<sf::Texture> paper_texture;
    std::shared_ptr<sf::Texture> scissors_texture;
    std::shared_ptr<sf::Texture> boss_texture;
    std::vector<std::shared_ptr<Enemy>> allEnemies;

    Map _map;
    Camera _camera;
    unsigned currentCameraCenterPoint = 0;

    std::shared_ptr<Hud> hud;
};

struct Scenes {
    static std::shared_ptr<Scene> menu;
    static std::shared_ptr<Scene> play;
    static std::shared_ptr<Scene> ending;
};

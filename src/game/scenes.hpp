#pragma once
#include "game_system.hpp"
#include "map.hpp"
#include "camera.hpp"

class MenuScene : public Scene {
public:
    MenuScene() = default;
    void update(const float& dt) override;
    void render() override;
    void load() override;
    void unload() override;

private:
    sf::Text _text;
    sf::Font _font;
};


class PlayScene : public Scene {
public:
    PlayScene() : _map(37.8947368421) {}

    void update(const float& dt) override;
    void render() override;
    void load() override;
    void unload() override;

private:
    std::shared_ptr<sf::Texture> player_texture;
    Map _map;
    Camera _camera;
    unsigned currentCameraCenterPoint = 0;
};

struct Scenes {
    static std::shared_ptr<Scene> menu;
    static std::shared_ptr<Scene> play;
};
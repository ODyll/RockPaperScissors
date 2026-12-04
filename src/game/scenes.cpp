#include "scenes.hpp"
#include "camera.hpp"
#include "ctrl_cmps.hpp"
#include "game_parameters.hpp"
#include "graphics_cmps.hpp"
#include "helper.hpp"
#include "hud.hpp"
#include "renderer.hpp"
#include "structures.hpp"
#include <cmath>
#include <iostream>
#include <memory>
#include <string>

using gs = GameSystem;
using param = Parameters;

std::shared_ptr<Scene> Scenes::menu;
std::shared_ptr<Scene> Scenes::play;
std::shared_ptr<Scene> Scenes::ending;

// Handles Main Menu Scene Logic
void MenuScene::update(const float &dt) {
  Scene::update(dt);

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) {
    gs::set_active_scene(Scenes::play);
  }
}

void MenuScene::render() { Scene::render(); }

void MenuScene::load() {
  font = std::make_shared<sf::Font>();
  if (!font->loadFromFile("resources/PolandCannedIntoKaito.ttf")) {
    std::cerr << "Cannot find font file\n";
    return;
  }

  bgTexture = std::make_shared<sf::Texture>();
  // resources/deathpaper.png -> Other wallpaper
  if (!bgTexture->loadFromFile("resources/imnotsureaboutthis.png")) {
    std::cerr << "Cannot find that file";
    return;
  }

  auto bg_ent = make_entity();
  auto bg_comp = bg_ent->add_component<SpriteComponent>();
  bg_comp->set_texure(bgTexture);
  bg_comp->get_sprite().setOrigin(bgTexture->getSize().x / 2.f,
                                  bgTexture->getSize().y / 2.f);
  bg_ent->set_position(
      sf::Vector2f(param::game_width / 2.f, param::game_height / 2.f));

  auto title_ent = make_entity();
  auto title_comp = title_ent->add_component<TextComponent>(
      *font, "RockPaperScissors", 50, sf::Color::White, param::game_width / 2.f,
      45, true);

  auto prompt_ent = make_entity();
  auto prompt_comp = prompt_ent->add_component<TextComponent>(
      *font, "Press enter to start...", 35, sf::Color::White,
      param::game_width / 2.f, param::game_height - 45, true);

  // if (title_comp->text) {
  // 	title_comp->text->setPosition(50.f, 50.f);
  // }
}

void MenuScene::unload() {}

//

void PlayScene::load() {
  std::shared_ptr<sf::Font> mainFont = std::make_shared<sf::Font>();
  if (!mainFont->loadFromFile("resources/PolandCannedIntoKaito.ttf")) {
    std::cerr << "Cannot find font file\n";
    return;
  }

  // Game text -> Marker
  for (auto &msg : gameMessages) {
    auto text_ent = make_entity();
    auto text_comp = text_ent->add_component<TextComponent>(
        *mainFont, msg.txt, 18, sf::Color::White, msg.pos.x, msg.pos.y, true,
        false);
  }

  player = std::make_shared<Player>(
      &_map, "resources/Game/PrettyBadCharacter-cape.png", 100, 30,
      sf::Vector2f(9.5, 14.0));

  // add player to entites to make sure it renders
  _entities.list.push_back(player);

  hud = std::make_shared<Hud>(player, sf::Vector2f(25, 25), 28, 30, mainFont);

  _entities.list.push_back(hud);

  // Load map
  sf::Image mapImage;

  // Change map here
  if (!mapImage.loadFromFile("resources/Maps/CoolioMap-Tut.png")) {
    std::cout << "Failed to load map sprite";
    return;
  }

  _map.CreateFromImage(mapImage);

  if (param::enabledEnemies) {
    // Load enemies -> Can improve this, as all enemies are the same currently
    for (auto &info : enemies) {
      std::shared_ptr<Enemy> enemy =
          std::make_shared<Enemy>(&_map, player, info);

      allEnemies.push_back(enemy);
      _entities.list.push_back(enemy);
    }
  }
}

void PlayScene::unload() {}

void PlayScene::update(const float &dt) {
  Scene::update(dt);

  {
    // World/Cell size marker
    // 18.f = new room size
    const float worldSize{18.f * _map.cellSize};

    int playerX = player->get_position().x;
    int playerY = player->get_position().y;

    float roomX = std::floor(playerX / worldSize);
    float roomY = std::floor(playerY / worldSize);

    float centerX = (roomX + 0.5f) * worldSize;
    float centerY = (roomY + 0.5f) * worldSize;

    _camera.setPosition({centerX, centerY});
  }

  if (param::debug) {
    // Helper function for showing character coordinates in terminal
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Tab)) {
      sf::Vector2f position = player->get_position();

      std::cout << '\n' << "{" << position.x << "f, " << position.y << "f},\n";
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::K)) {
      player->decreaseHealth(100);
    }
  }

  // Check player health and update hud.
  if (player && hud->isAlive()) {
    int currHealth = player->checkHealth();
    int currScore = player->checkScore();

    hud->updateHealth(currHealth);
    hud->updateScore(player->checkScore());

    if (player->checkHealth() <= 0) {
      _camera.setPosition(sf::Vector2f(param::game_width / 2.f, param::game_height / 2.f));
      Scenes::ending = std::make_shared<EndingScene>(player);
      Scenes::ending->load();
      std::cout << "player has died. ending the game";
      GameSystem::set_active_scene(Scenes::ending);
    }
  }

  bool allDead = true;
  // Block for ending game if all enemies die
  if (allEnemies.size() > 0) {
    for (auto enemy : allEnemies) {
      if (enemy->isAlive()) {
        allDead = false;
      }
    }
  }

  if (allDead) {
    _camera.setPosition(sf::Vector2f(param::game_width / 2.f, param::game_height / 2.f));
    Scenes::ending = std::make_shared<EndingScene>(player);
    Scenes::ending->load();
    gs::set_active_scene(Scenes::ending);
  }
}

void PlayScene::render() {

  _map.Draw();

  Scene::render();
}

EndingScene::EndingScene(std::shared_ptr<Player> player) {
  pScore = player->checkScore();
}

// Handles Main Menu Scene Logic
void EndingScene::update(const float &dt) {
  Scene::update(dt);

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) {
    Scenes::play = std::make_shared<PlayScene>();
    Scenes::play->load();

    gs::set_active_scene(Scenes::play);
  }
}

void EndingScene::render() { Scene::render(); }

void EndingScene::load() {
  font = std::make_shared<sf::Font>();
  if (!font->loadFromFile("resources/PolandCannedIntoKaito.ttf")) {
    std::cerr << "Cannot find font file\n";
    return;
  }

  // Makes title
  auto title_ent = make_entity();
  auto title_comp = title_ent->add_component<TextComponent>(
      *font, "RockPaperScissors", 50, sf::Color::White, param::game_width / 2.f,
      45, true);

  // Makes ending text
  auto text_ent = make_entity();
  auto text_comp = text_ent->add_component<TextComponent>(
      *font, "Game Over!", 45, sf::Color::Red, param::game_width / 2.f,
      param::game_height / 2.f, true);

  auto score_ent = make_entity();
  auto score_comp = score_ent->add_component<TextComponent>(
      *font, std::to_string(pScore) + " points", 45, sf::Color::Red, param::game_width / 2.f,
      param::game_height / 2.f + 50, true);


  // Makes press to start
  auto prompt_ent = make_entity();
  auto prompt_comp = prompt_ent->add_component<TextComponent>(
      *font, "Press enter to start...", 35, sf::Color::White,
      param::game_width / 2.f, param::game_height - 45, true);
}

void EndingScene::unload() {}

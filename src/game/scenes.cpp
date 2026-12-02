#include "scenes.hpp"
#include "camera.hpp"
#include "ctrl_cmps.hpp"
#include "game_parameters.hpp"
#include "graphics_cmps.hpp"
#include "helper.hpp"
#include "physics_cmps.hpp"
#include "renderer.hpp"
#include <cmath>
#include <iostream>
#include <string>
#include "structures.hpp"

using gs = GameSystem;
using param = Parameters;

std::shared_ptr<Scene> Scenes::menu;
std::shared_ptr<Scene> Scenes::play;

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
  bg_ent->set_position(sf::Vector2f(param::game_width / 2.f, param::game_height / 2.f));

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
  mainFont = std::make_shared<sf::Font>();
  if (!mainFont->loadFromFile("resources/PolandCannedIntoKaito.ttf")) {
    std::cerr << "Cannot find font file\n";
    return;
  }

  // Game text -> Marker
  for (auto& msg: gameMessages) {
    auto text_ent = make_entity();
    auto text_comp = text_ent->add_component<TextComponent>(
      *mainFont, msg.txt, 16, sf::Color::White, msg.pos.x, msg.pos.y, true, false
    );
  }

  // Create player
  player_texture = std::make_shared<sf::Texture>();
  player_texture->loadFromFile("resources/Game/PrettyBadCharacter-cape.png");

  // std::shared_ptr<Entity> player = make_entity();
  player = make_entity();
  player->set_position(sf::Vector2f(9.5 * _map.cellSize, 7.5 * _map.cellSize));
  player->setHealth(100); // Sets player health to 100.

  auto s = player->add_component<SpriteComponent>();
  s->set_texure(player_texture);
  s->get_sprite().setOrigin(player_texture->getSize().x / 2.f,
                            player_texture->getSize().y / 2.f);
  s->get_sprite().setScale(param::player_size / player_texture->getSize().x,
                           param::player_size / player_texture->getSize().y);

  player->add_component<KeyboardMovementComponent>();
  player->add_component<PhysicsComponent>(&_map);

  // HUD Loading
  

  auto hud_ent = make_entity();

  float x = 25;
  float y = 25;
  int fontSize = 28;
  int elementGap = 15;

  scoreText = hud_ent->add_component<TextComponent>(
      *mainFont,
      "Score: ", //+ std::to_string(player->checkScore()),
      fontSize, sf::Color::White, x, y, false, true);

  // Save the text component into hud for now, can expand later
  hpText = hud_ent->add_component<TextComponent>(
      *mainFont, "HP: " + std::to_string(player->checkHealth()), fontSize,
      sf::Color::White, x, y + fontSize + elementGap, false, true);

  // Load enemy textures
  rock_texture = std::make_shared<sf::Texture>();
  rock_texture->loadFromFile("resources/Game/NotBadRock2.png");

  paper_texture = std::make_shared<sf::Texture>();
  paper_texture->loadFromFile("resources/Game/Paper.png");

  scissors_texture = std::make_shared<sf::Texture>();
  scissors_texture->loadFromFile("resources/Game/NotSoBadScissors.png");

  boss_texture = std::make_shared<sf::Texture>();
  boss_texture->loadFromFile("resources/Paper.png");

  // Load map
  sf::Image mapImage;

  // Change map here
  if (!mapImage.loadFromFile("resources/Maps/CoolioMap.png")) {
    std::cout << "Failed to load map sprite";
    return;
  }

  _map.CreateFromImage(mapImage);

  if (param::enabledEnemies) {
    // Load enemies -> Can improve this, as all enemies are the same currently
    for (auto &info : enemies) {
      std::shared_ptr<Entity> enemy = make_entity();

      enemy->set_position(info.pos);
      enemy->add_component<EnemyMovementComponent>(player);
      enemy->setHealth(
          50); // Sets enemy health to 50, could be moved into struct at TOF.

      auto eS = enemy->add_component<SpriteComponent>();

      // Sets texture based on type
      if (info.type == Rock) {
        eS->set_texure(rock_texture);
        eS->get_sprite().setOrigin(rock_texture->getSize().x / 2.f,
                                   rock_texture->getSize().y / 2.f);
        eS->get_sprite().setScale(
            param::player_size / rock_texture->getSize().x,
            param::player_size / rock_texture->getSize().y);

      } else if (info.type == Paper) {
        eS->set_texure(paper_texture);
        eS->get_sprite().setOrigin(paper_texture->getSize().x / 2.f,
                                   paper_texture->getSize().y / 2.f);
        eS->get_sprite().setScale(
            param::player_size / paper_texture->getSize().x,
            param::player_size / paper_texture->getSize().y);

      } else if (info.type == Scissors) {
        eS->set_texure(scissors_texture);
        eS->get_sprite().setOrigin(scissors_texture->getSize().x / 2.f,
                                   scissors_texture->getSize().y / 2.f);
        eS->get_sprite().setScale(
            param::player_size / scissors_texture->getSize().x,
            param::player_size / scissors_texture->getSize().y);
      } else if (info.type == Boss) {
        eS->set_texure(boss_texture);
        eS->get_sprite().setOrigin(boss_texture->getSize().x / 2.f,
                                   boss_texture->getSize().y / 2.f);
        eS->get_sprite().setScale(
            param::boss_size / boss_texture->getSize().x,
            param::boss_size / boss_texture->getSize().y);
      }

      enemy->add_component<PhysicsComponent>(&_map);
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

  // if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
  // {
  // 	if (!_map.cameraPoints.empty())
  // 	{
  // 		_camera.setPosition(_map.cameraPoints[currentCameraCenterPoint]);
  //
  // 		currentCameraCenterPoint++;
  //
  // 		if (currentCameraCenterPoint >= _map.cameraPoints.size())
  // 		{
  // 			currentCameraCenterPoint = 0;
  // 		}
  // 	}
  // }

  // if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) && _camera.position.y >
  // 0.f) 	_camera.move(0.f, -720.f + _map.cellSize);
  //
  // if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) && _camera.position.y <
  // 720.f) 	_camera.move(0.f, 720.f - _map.cellSize);
  //
  // if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) && _camera.position.x >
  // 0.f) 	_camera.move(-720.f + _map.cellSize, 0.f);
  //
  // if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) && _camera.position.x <
  // 720.f) 	_camera.move(720.f - _map.cellSize, 0.f);

  // Helper function for showing character coordinates in terminal
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Tilde)) {
    sf::Vector2f position = player->get_position();

    std::cout << '\n' << "{" << position.x << "f, " << position.y << "f},\n";

    player->setHealth(player->checkHealth() - 1);
  }

  // Check player health and update hud.
  if (player && hpText && scoreText) {
    int currHealth = player->checkHealth();
    // int currScore = player->checkScore();

    hpText->updateText("HP: " + std::to_string(currHealth));

    // hud->updateScore("Score: ");
  }
}

void PlayScene::render() {

  _map.Draw();

  Scene::render();
}

// Handles Main Menu Scene Logic
void EndingScene::update(const float &dt) {
  Scene::update(dt);

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) {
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

  // Makes press to start
  auto prompt_ent = make_entity();
  auto prompt_comp = prompt_ent->add_component<TextComponent>(
      *font, "Press enter to start...", 35, sf::Color::White,
      param::game_width / 2.f, param::game_height - 45, true);
}

void EndingScene::unload() {}

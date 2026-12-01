#include "scenes.hpp"
#include "game_parameters.hpp"
#include "renderer.hpp"
#include "graphics_cmps.hpp"
#include "ctrl_cmps.hpp"
#include "physics_cmps.hpp"
#include <iostream>
#include "camera.hpp"

using gs = GameSystem;
using param = Parameters;

std::shared_ptr<Scene> Scenes::menu;
std::shared_ptr<Scene> Scenes::play;

// Handles Main Menu Scene Logic
void MenuScene::update(const float& dt) {
	Scene::update(dt);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) {
		gs::set_active_scene(Scenes::play);
	}
}

void MenuScene::render() {
	Scene::render();
}

void MenuScene::load() {
	font = std::make_shared<sf::Font>();
	if (!font->loadFromFile("resources/PolandCannedIntoKaito.ttf")) {
		std::cerr << "Cannot find font file\n";
		return;
	}

	auto title_ent = make_entity();
	auto title_comp = title_ent->add_component<TextComponent>(
		*font,
		"RockPaperScissors",
		50,
		sf::Color::White,
		param::game_width / 2.f,
		45,
		true
	);

	auto prompt_ent = make_entity();
	auto prompt_comp = prompt_ent->add_component<TextComponent>(
		*font,
		"Press enter to start...",
		35,
		sf::Color::White,
		param::game_width / 2.f,
		param::game_height - 45,
		true
	);

	// if (title_comp->text) {
	// 	title_comp->text->setPosition(50.f, 50.f);
	// }
}

void MenuScene::unload() {}

//

void PlayScene::load() {

	// Create player
	player_texture = std::make_shared<sf::Texture>();
	player_texture->loadFromFile("resources/Game/PrettyBadCharacter-cape.png");

	// std::shared_ptr<Entity> player = make_entity();
	player = make_entity();
	player->set_position(sf::Vector2f(9.5 * _map.cellSize, 4.5 * _map.cellSize));


	auto s = player->add_component<SpriteComponent>();
	s->set_texure(player_texture);
	s->get_sprite().setOrigin(player_texture->getSize().x / 2.f, player_texture->getSize().y / 2.f);
	s->get_sprite().setScale(param::player_size/player_texture->getSize().x,param::player_size/player_texture->getSize().y);

	player->add_component<KeyboardMovementComponent>();
	player->add_component<PhysicsComponent>(&_map);

	// Test enemy below
	enemy1_texture = std::make_shared<sf::Texture>();
	enemy1_texture->loadFromFile("resources/Game/NotBadRock2.png");

	
	// Load map 
	sf::Image mapImage;

	// Change map here
	if (!mapImage.loadFromFile("resources/map test.png"))
	{
		std::cout << "Failed to load map sprite";
		return;
	}

	_map.CreateFromImage(mapImage);

	// Vector of enemy locations
	const std::vector<sf::Vector2f> enemy_locations = {
		{532.991f, 648.93f},
		{178.137f, 648.93f}
	};

	// Load enemies -> Can improve this, as all enemies are the same currently
	for (auto location: enemy_locations) {
		std::shared_ptr<Entity> enemy = make_entity();
		enemy->set_position(location);
		enemy->add_component<EnemyMovementComponent>(player);

		auto eS = enemy->add_component<SpriteComponent>();
		eS->set_texure(enemy1_texture);
		eS->get_sprite().setOrigin(enemy1_texture->getSize().x / 2.f, enemy1_texture->getSize().y / 2.f);
		eS->get_sprite().setScale(param::player_size/enemy1_texture->getSize().x, param::player_size/enemy1_texture->getSize().y);

		enemy->add_component<PhysicsComponent>(&_map);
	}
}

void PlayScene::unload() {
}

void PlayScene::update(const float& dt) {
	Scene::update(dt);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
	{
		if (!_map.cameraPoints.empty())
		{
			_camera.setPosition(_map.cameraPoints[currentCameraCenterPoint]);

			currentCameraCenterPoint++;

			if (currentCameraCenterPoint >= _map.cameraPoints.size())
			{
				currentCameraCenterPoint = 0;
			}
		}
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) && _camera.position.y > 0.f)
		_camera.move(0.f, -720.f + _map.cellSize);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) && _camera.position.y < 720.f)
		_camera.move(0.f, 720.f - _map.cellSize);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) && _camera.position.x > 0.f)
		_camera.move(-720.f + _map.cellSize, 0.f);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) && _camera.position.x < 720.f)
		_camera.move(720.f - _map.cellSize, 0.f);

	// Helper function for showing character coordinates in terminal
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Tilde)) {
		sf::Vector2f position  = player->get_position();

		std::cout << '\n' << "{" << position.x << "f, " << position.y << "f},\n";
	}
}

void PlayScene::render() {

	_map.Draw();

	Scene::render();
}

// Handles Main Menu Scene Logic
void EndingScene::update(const float& dt) {
	Scene::update(dt);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) {
		gs::set_active_scene(Scenes::play);
	}
}

void EndingScene::render() {
	Scene::render();
}

void EndingScene::load() {
	font = std::make_shared<sf::Font>();
	if (!font->loadFromFile("resources/PolandCannedIntoKaito.ttf")) {
		std::cerr << "Cannot find font file\n";
		return;
	}

	auto title_ent = make_entity();
	auto title_comp = title_ent->add_component<TextComponent>(
		*font,
		"RockPaperScissors",
		50,
		sf::Color::White,
		param::game_width / 2.f,
		45,
		true
	);

	auto text_ent = make_entity();
	auto text_comp = text_ent->add_component<TextComponent>(
		*font,
		"Game Over!",
		45,
		sf::Color::Red,
		param::game_width / 2.f,
		param::game_height / 2.f,
		true
	);

	auto prompt_ent = make_entity();
	auto prompt_comp = prompt_ent->add_component<TextComponent>(
		*font,
		"Press enter to start...",
		35,
		sf::Color::White,
		param::game_width / 2.f,
		param::game_height - 45,
		true
	);
}

void EndingScene::unload() {}

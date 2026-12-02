#pragma once
#include "ecm.hpp"
#include "ctrl_cmps.hpp"
#include "physics_cmps.hpp"

class player : public Entity {
private:
  // Components
  std::shared_ptr<KeyboardMovementComponent> movement;
  std::shared_ptr<sf::Texture> texture;
  std::shared_ptr<PhysicsComponent> physicsComp;

  sf::Vector2f pSpawnPos;

public:
  player(Map* map, 
         std::string& texturePath,
         int health,
         int moveSpeed,
         sf::Vector2f spawnPos);

  void init();
};


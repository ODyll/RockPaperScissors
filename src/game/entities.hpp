#pragma once

#include "ecm.hpp"
#include "ctrl_cmps.hpp"
#include "physics_cmps.hpp"
#include "graphics_cmps.hpp"
#include "structures.hpp"

class Player : public Entity {
private:
  // Components
  std::shared_ptr<KeyboardMovementComponent> movement;
  std::shared_ptr<sf::Texture> texture;
  std::shared_ptr<PhysicsComponent> physicsComp;
  std::shared_ptr<SpriteComponent> sprite;

  sf::Vector2f pSpawnPos;

  int pHealth = 100;
  int pScore = 0;

public:
  Player(Map* map, 
         const std::string& texturePath,
         int health,
         int moveSpeed,
         sf::Vector2f spawnPos);

  void update(const float &dt) override;

  int checkScore();
  int checkHealth();
  void increaseScore(int score);
  void decreaseHealth(int damage);
};

class Enemy : public Entity {
private:
  std::shared_ptr<sf::Texture> texture;

  // Components
  std::shared_ptr<PhysicsComponent> physicsComp;
  std::shared_ptr<SpriteComponent> sprite;
  std::shared_ptr<EnemyMovementComponent> movement;

  enemyDetails pDetails;
  sf::Vector2f pSpawnPos;

  std::shared_ptr<Player> pTarget;

  int pHealth = 100;

public:
  Enemy(Map* map, 
         const std::string& texturePath,
         int health,
         int moveSpeed,
         sf::Vector2f spawnPos,
         std::shared_ptr<Player> enemy,
         enemyDetails target);

  void update(const float &dt) override;

  int checkScore();
  int checkHealth();
  void increaseScore();
  void decreaseHealth(int damage);
};


#pragma once

#include "ecm.hpp"
#include "ctrl_cmps.hpp"
#include "physics_cmps.hpp"
#include "graphics_cmps.hpp"
#include "structures.hpp"
#include "scenes.hpp"

class Player : public Entity {
private:
  Map* pMap = nullptr;

  // Components
  std::shared_ptr<KeyboardMovementComponent> movement;
  std::shared_ptr<sf::Texture> texture;
  std::shared_ptr<PhysicsComponent> physicsComp;
  std::shared_ptr<SpriteComponent> sprite;

  sf::Vector2f pSpawnPos;

  int pHealth = 100;
  int pScore = 0;

  // Weapon
  enemyType pWeapon = Rock;

  std::shared_ptr<sf::Texture> weaponTexture;
  std::shared_ptr<SpriteComponent> weaponSprite;

public:
  Player(Map* map, 
         const std::string& texturePath,
         int health,
         int moveSpeed,
         sf::Vector2f spawnPos);

  void update(const float &dt) override;


  // Handle Score
  int checkScore();
  void increaseScore(int score);


  // Handle health
  int checkHealth();
  void decreaseHealth(int damage);

  // Weapons
  void changeWeapon(enemyType weapon);
  enemyType currentWeapon();
};

class Enemy : public Entity {
private:
  std::shared_ptr<sf::Texture> texture;

  // Components
  std::shared_ptr<PhysicsComponent> physicsComp;
  std::shared_ptr<SpriteComponent> sprite;
  std::shared_ptr<EnemyMovementComponent> movement;

  enemyDetails pDetails;

  std::shared_ptr<Player> pTarget;

  int pHealth = 100;
  bool isDead = false;

  // cooldown for attacking
  float cooldown = 1.5f;

public:
  Enemy(Map* map, 
         std::shared_ptr<Player> enemy,
         enemyDetails target);

  void update(const float &dt) override;

  int checkScore();
  int checkHealth();
  void increaseScore();
  void decreaseHealth(int damage);
  void setTexture();

  bool nextToPlayer();
  bool checkWeapon(enemyType playerWeapon, enemyType target);

  void setDead();
};


#include "entities.hpp"
#include "helper.hpp"
#include "structures.hpp"
#include <iostream>

Player::Player(Map *map, const std::string &texturePath, int health,
               int moveSpeed, sf::Vector2f spawnPos)
    : pMap(map), texture(std::make_shared<sf::Texture>()) {
  pHealth = health;
  pMovespeed = moveSpeed;

  // Load player texture
  texture->loadFromFile(texturePath);

  // Create all player components and bind to mvs
  sprite = add_component<SpriteComponent>();
  physicsComp = add_component<PhysicsComponent>(map);
  movement = add_component<KeyboardMovementComponent>();
  weaponSprite = add_component<SpriteComponent>();

  // Setup sprite
  sprite->set_texure(texture);
  sprite->get_sprite().setOrigin(texture->getSize().x / 2.f,
                                 texture->getSize().y / 2.f);

  sprite->get_sprite().setScale(Parameters::player_size / texture->getSize().x,
                                Parameters::player_size / texture->getSize().y);

  // Set spawn position
  set_position(
      sf::Vector2f(spawnPos.x * pMap->cellSize, spawnPos.y * pMap->cellSize));

  changeWeapon(Rock);
}

void Player::changeWeapon(enemyType weapon) {
  if (weapon == Rock) {
    weaponTexture = std::make_shared<sf::Texture>();
    weaponTexture->loadFromFile("resources/Rock.png");
  } else if (weapon == Paper) {
    weaponTexture = std::make_shared<sf::Texture>();
    weaponTexture->loadFromFile("resources/Paper.png");
  } else if (weapon == Scissors) {
    weaponTexture = std::make_shared<sf::Texture>();
    weaponTexture->loadFromFile("resources/Scissors.png");
  }

  weaponSprite->set_texure(weaponTexture);
  weaponSprite->get_sprite().setOrigin(texture->getSize().x / 2.f,
                                       texture->getSize().y / 2.f);

  weaponSprite->get_sprite().setScale(texture->getSize().x / 17.f,
                                      texture->getSize().y / 17.f);

  // Set spawn position

  // Handle setting position in update
  pWeapon = weapon;
}

void Player::update(const float &dt) {
  Entity::update(dt);

  if (weaponSprite) {
    // Get a relative position
    sf::Vector2f weaponOffset(-30.f, 6.f);
    weaponSprite->get_sprite().setPosition(get_position() + weaponOffset);
  }

  // Weapon switching
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1)) {
    changeWeapon(Rock);
  }

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2)) {
    changeWeapon(Paper);
  }

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3)) {
    changeWeapon(Scissors);
  }
}

int Player::checkHealth() { return pHealth; }

int Player::checkScore() { return pScore; }

void Player::decreaseHealth(int health) { pHealth -= health; }

void Player::increaseScore(int score) {
  pScore += score;
}

enemyType Player::currentWeapon() { return pWeapon; }

Enemy::Enemy(Map *map, std::shared_ptr<Player> enemyPlayer,
             enemyDetails details)
    : texture(std::make_shared<sf::Texture>()), pDetails(details),
      pTarget(enemyPlayer) {
  pHealth = details.health;

  // Load player texture
  setTexture();

  // Create all player components and bind to mvs
  sprite = add_component<SpriteComponent>();
  physicsComp = add_component<PhysicsComponent>(
      map, pDetails.type == Boss ? 2.0f : 1.0f
  );;
  movement = add_component<EnemyMovementComponent>(pTarget);

  // Setup sprite
  sprite->set_texure(texture);
  sprite->get_sprite().setOrigin(texture->getSize().x / 2.f,
                                 texture->getSize().y / 2.f);

  float scaleSize = 0.f;
  if (pDetails.type == Boss) {
    scaleSize = Parameters::player_size * 2;
  } else {
    scaleSize = Parameters::player_size;
  }
  sprite->get_sprite().setScale(scaleSize / texture->getSize().x,
                                scaleSize / texture->getSize().y);

  // Set spawn position
  set_position(pDetails.pos);
}

void Enemy::update(const float &dt) {

  if (pDead) {
    return;
  }

  Entity::update(dt);
  // Attacking logic below -> For both player & enemy

  // Check cooldown
  if (cooldown > 0.f) {
    cooldown -= dt;
  }
  if (cooldown <= 0.f) {
    cooldown = 0.f;
  }

  // Get distance between each enemy and player
  float distance = distanceBetweenVecs(pTarget->get_position(), get_position());

  // Conditional for doing damage
  if (distance < 10 && cooldown <= 0.f) {
    if (checkWeapon(pTarget->currentWeapon(), pDetails.type)) {
      // Damage to enemy
      pHealth -= 100;
      if (pHealth <= 0) {
        pDead = true;
        sprite->get_sprite().setColor(sf::Color(255, 255, 255, 0));
      }
      cooldown = 1.5f;
      pTarget->increaseScore(10);
      // Damage to player
    } else if (!(pTarget->currentWeapon() == pDetails.type)) {
      pTarget->decreaseHealth(20);
      cooldown = 1.5f;
    }
  }
}

void Enemy::setTexture() {
  if (pDetails.type == Rock) {
    texture = std::make_shared<sf::Texture>();
    // texture->loadFromFile("resources/Game/NotBadRock2.png");
    texture->loadFromFile("resources/Rock.png");
  } else if (pDetails.type == Paper) {
    texture = std::make_shared<sf::Texture>();
    // texture->loadFromFile("resources/Game/Paper.png");
    texture->loadFromFile("resources/Paper.png");
  } else if (pDetails.type == Scissors) {
    texture = std::make_shared<sf::Texture>();
    // texture->loadFromFile("resources/Game/NotSoBadScissors.png");
    texture->loadFromFile("resources/Scissors.png");
  } else if (pDetails.type == Boss) {
    texture->loadFromFile("resources/Game/NotBadRock.png");
  }
}

bool Enemy::checkWeapon(enemyType playerWeapon, enemyType target) {
  if (playerWeapon == Rock && target == Scissors) {
    return true;
  } else if (playerWeapon == Paper && target == Rock) {
    return true;
  } else if (playerWeapon == Scissors && target == Paper) {
    return true;
  } else {
    return false;
  }
}

bool Enemy::isAlive() {
  return !pDead;
}

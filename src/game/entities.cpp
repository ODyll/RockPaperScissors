#include "entities.hpp"
#include "structures.hpp"

Player::Player(Map* map, 
         const std::string& texturePath,
         int health,
         int moveSpeed,
         sf::Vector2f spawnPos) 
        : pMap(map),
          texture(std::make_shared<sf::Texture>())
{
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
  set_position(sf::Vector2f(spawnPos.x * pMap->cellSize, spawnPos.y * pMap->cellSize));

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

  weaponSprite->get_sprite().setScale(texture->getSize().x / 15.f, texture->getSize().y / 15.f);

  // Set spawn position

  // Handle setting position in update
  pWeapon = weapon;
}

void Player::update(const float &dt) {
  Entity::update(dt);

  if (weaponSprite) {
    // Get a relative position 
    sf::Vector2f weaponOffset(14.f, 4.f);
    weaponSprite->get_sprite().setPosition(get_position() + weaponOffset);
  }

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

int Player::checkHealth() {
  return pHealth;
}

int Player::checkScore() {
  return pScore;
}

//
Enemy::Enemy(Map* map, 
         std::shared_ptr<Player> enemyPlayer,
         enemyDetails details)
        : texture(std::make_shared<sf::Texture>()),
          pDetails(details),
          pTarget(enemyPlayer)
{
  pHealth = details.health;

  // Load player texture
  setTexture();

  // Create all player components and bind to mvs
  sprite = add_component<SpriteComponent>();
  physicsComp = add_component<PhysicsComponent>(map);
  movement = add_component<EnemyMovementComponent>(pTarget);

  // Setup sprite
  sprite->set_texure(texture);
  sprite->get_sprite().setOrigin(texture->getSize().x / 2.f,
                            texture->getSize().y / 2.f);

  sprite->get_sprite().setScale(Parameters::player_size / texture->getSize().x,
                           Parameters::player_size / texture->getSize().y);

  // Set spawn position
  set_position(pDetails.pos);
}

void Enemy::update(const float &dt) {
  Entity::update(dt);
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
  }
}

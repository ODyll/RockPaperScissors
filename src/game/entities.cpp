#include "entities.hpp"

Player::Player(Map* map, 
         const std::string& texturePath,
         int health,
         int moveSpeed,
         sf::Vector2f spawnPos) 
        : texture(std::make_shared<sf::Texture>())
{
  pHealth = health;
  pMovespeed = moveSpeed;

  // Load player texture
  texture->loadFromFile(texturePath);

  // Create all player components and bind to mvs
  sprite = add_component<SpriteComponent>();
  physicsComp = add_component<PhysicsComponent>(map);
  movement = add_component<KeyboardMovementComponent>();

  // Setup sprite
  sprite->set_texure(texture);
  sprite->get_sprite().setOrigin(texture->getSize().x / 2.f,
                            texture->getSize().y / 2.f);

  sprite->get_sprite().setScale(Parameters::player_size / texture->getSize().x,
                           Parameters::player_size / texture->getSize().y);

  // Set spawn position
  set_position(sf::Vector2f(spawnPos.x * map->cellSize, spawnPos.y * map->cellSize));

}

void Player::update(const float &dt) {
  Entity::update(dt);
}

int Player::checkHealth() {
  return pHealth;
}

int Player::checkScore() {
  return pScore;
}

//
Enemy::Enemy(Map* map, 
         const std::string& texturePath,
         int health,
         int moveSpeed,
         sf::Vector2f spawnPos,
         std::shared_ptr<Player> enemyPlayer,
         enemyDetails details)
        : texture(std::make_shared<sf::Texture>()),
          pDetails(details),
          pTarget(enemyPlayer)
{
  pHealth = health;
  pMovespeed = moveSpeed;

  // Load player texture
  texture->loadFromFile(texturePath);

  // Create all player components and bind to mvs
  sprite = add_component<SpriteComponent>();
  physicsComp = add_component<PhysicsComponent>(map);
  movement = add_component<EnemyMovementComponent>(this, pEnemyPlayer);

  // Setup sprite
  sprite->set_texure(texture);
  sprite->get_sprite().setOrigin(texture->getSize().x / 2.f,
                            texture->getSize().y / 2.f);

  sprite->get_sprite().setScale(Parameters::player_size / texture->getSize().x,
                           Parameters::player_size / texture->getSize().y);

  // Set spawn position
  set_position(sf::Vector2f(spawnPos.x * map->cellSize, spawnPos.y * map->cellSize));

}

void Player::update(const float &dt) {
  Entity::update(dt);
}

int Player::checkHealth() {
  return pHealth;
}

int Player::checkScore() {
  return pScore;
}





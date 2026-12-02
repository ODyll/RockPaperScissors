#include "entities.hpp"

player::player(Map* map, 
         std::string& texturePath,
         int health,
         int moveSpeed,
         sf::Vector2f spawnPos) 
          : pHealth(health),
  pMovespeed(moveSpeed),
  pSpawnPos(spawnPos),
  texture(std::make_shared<sf::Texture>())
{
  texture->loadFromFile(texturePath);
  sprite->set_texure(texture);

  physicsComp = add_component<PhysicsComponent>(map);
  movement = add_component<KeyboardMovementComponent>();
};

#include "ctrl_cmps.hpp"
#include "game_parameters.hpp"
#include "game_system.hpp"
#include "physics_cmps.hpp"

using gs = GameSystem;
using param = Parameters;

// Checks the keyboard then moves the player given input
// Gets parent in order to move using PhysicsComponent
void KeyboardMovementComponent::update(const float& dt) {
    sf::Vector2f direction(0.0f, 0.0f);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        direction.x -= 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        direction.x += 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
        _parent->get_components<PhysicsComponent>()[0]->jump();
    }

    _parent->get_components<PhysicsComponent>()[0]->move(direction * _speed * dt);
}

// Inititalises using a pointer to the parent
KeyboardMovementComponent::KeyboardMovementComponent(Entity* p)
    : _speed(param::player_speed), Component(p) {}


// Enemy movement logic
void EnemyMovementComponent::update(const float& dt) {

}

EnemyMovementComponent::EnemyMovementComponent(Entity* p)
    : _speed(param::enemy_speed), Component(p) {}

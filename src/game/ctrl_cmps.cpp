#include "ctrl_cmps.hpp"
#include "game_parameters.hpp"
#include "game_system.hpp"
#include "physics_cmps.hpp"
#include "graphics_cmps.hpp"
#include <iostream>

using gs = GameSystem;
using param = Parameters;

// Checks the keyboard then moves the player given input
// Gets parent in order to move using PhysicsComponent
void KeyboardMovementComponent::update(const float& dt) {
    sf::Vector2f direction(0.0f, 0.0f);

    auto sprite = _parent->get_components<SpriteComponent>();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        direction.x -= 1.0f;
        sprite[0]->flipSprite(-1);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        direction.x += 1.0f;
        sprite[0]->flipSprite(1);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
        _parent->get_components<PhysicsComponent>()[0]->jump();
    }

    _parent->get_components<PhysicsComponent>()[0]->move(direction * _speed * dt);
}

// Inititalises using a pointer to the parent
KeyboardMovementComponent::KeyboardMovementComponent(Entity* p)
    : _speed(param::player_speed), Component(p) {}


// Enemy movement logic -> Simple following logic using the x axis to gauge distance
// TODO: Make this work using overall distance instead of just using the x axis
void EnemyMovementComponent::update(const float& dt) {
    sf::Vector2f dir(0.0f, 0.0f);

    float e_p_distance = pEnemyTarget->get_position().x - _parent->get_position().x;

    std::cout << "\n" << e_p_distance;

    auto sprite = _parent->get_components<SpriteComponent>();

    // Pixelss........
    // Player is to the right
    if (e_p_distance > 0.f && e_p_distance <= 125.f ) {
        dir.x = 1.0f;
        sprite[0]->flipSprite(1);
    // Player is to the left
    } else if (e_p_distance < 0.f && e_p_distance >= -125.f) {
        dir.x = -1.0f;
        sprite[0]->flipSprite(-1);
    } else {
        dir.x = 0.f;
    }

    _parent->get_components<PhysicsComponent>()[0]->move(dir * _speed * dt);
}

EnemyMovementComponent::EnemyMovementComponent(Entity* p, std::shared_ptr<Entity> target)
    : _speed(param::enemy_speed), pEnemyTarget(target), Component(p) {}

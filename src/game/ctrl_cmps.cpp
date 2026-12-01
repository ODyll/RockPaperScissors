#include "ctrl_cmps.hpp"
#include "game_parameters.hpp"
#include "game_system.hpp"
#include "physics_cmps.hpp"
#include "graphics_cmps.hpp"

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
void EnemyMovementComponent::update(const float& dt) {
    sf::Vector2f dir(0.0f, 0.0f);

    float e_p_distance = pEnemyTarget->get_position().x - _parent->get_position().x;

    auto sprite = _parent->get_components<SpriteComponent>();

    if (e_p_distance > 10.0f) {
        dir.x = 1.0f;
        sprite[0]->flipSprite(1);
    } else if (e_p_distance < -10.0f) {
        dir.x = -1.0f;
        sprite[0]->flipSprite(-1);
    } else {
        dir.x = 0.f;
    }

    _parent->get_components<PhysicsComponent>()[0]->move(dir * _speed * dt);
}

EnemyMovementComponent::EnemyMovementComponent(Entity* p, std::shared_ptr<Entity> target)
    : _speed(param::enemy_speed), pEnemyTarget(target), Component(p) {}

#include "ctrl_cmps.hpp"
#include "game_parameters.hpp"
#include "game_system.hpp"
#include "physics_cmps.hpp"
#include "graphics_cmps.hpp"
#include <cmath>

using gs = GameSystem;
using param = Parameters;

// Checks the keyboard then moves the player given input
// Gets parent in order to move using PhysicsComponent
void KeyboardMovementComponent::update(const float& dt) {
    sf::Vector2f direction(0.0f, 0.0f);

    auto sprite = _parent->get_components<SpriteComponent>();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        direction.x -= 1.0f;
        sprite[0]->flipSprite(-1);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        direction.x += 1.0f;
        sprite[0]->flipSprite(1);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
        _parent->get_components<PhysicsComponent>()[0]->jump();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
        _parent->get_components<PhysicsComponent>()[0]->pass();
    }
    _parent->get_components<PhysicsComponent>()[0]->move(direction * _speed * dt);
}

// Inititalises using a pointer to the parent
KeyboardMovementComponent::KeyboardMovementComponent(Entity* p)
    : _speed(param::player_speed), Component(p) {}


// TODO: Make this work using overall distance instead of just using the x axis
void EnemyMovementComponent::update(const float& dt) {
    int currPosition = _parent->get_position().x;

    sf::Vector2f dir(0.0f, 0.0f);

    float e_p_horizontalDistance = pEnemyTarget->get_position().x - _parent->get_position().x;
    float e_p_verticalDistance = pEnemyTarget->get_position().y - _parent->get_position().y;

    auto sprite = _parent->get_components<SpriteComponent>();

    // Pixelss........
    float distance = distanceBetweenVecs(pEnemyTarget->get_position(), _parent->get_position());

    // Handles following logic, sprite flipping
    if (distance > 0.f && distance <= 200.f ) {
        if (e_p_horizontalDistance > 3.f)
        {
            dir.x = 1.0f;
            sprite[0]->flipSprite(1);
        } else if(e_p_horizontalDistance < -3.f) {
            dir.x = -1.0f;
        } else {
            dir.x = 0.f;
        }
    } else {
        dir.x = 0.f;
    };

    //Timer and passing through semisolids logic
    timer += dt;
    if (timer >= 1.0f) {
        timer = 0.f;
        if (e_p_verticalDistance > 0 &&  distance >= -200.f && distance <= 200.f) {
            _parent->get_components<PhysicsComponent>()[0]->pass();
        }
        // Enemy will try to jump every second if it's running into a wall
        if (dir.x != 0.f) {
            float currentX = _parent->get_position().x;
            if (e_p_verticalDistance < 0) {
                if (std::abs(currentX - prevDistanceCheck) <= 5.0f) {
                    _parent->get_components<PhysicsComponent>()[0]->jump();
                }
            }

            prevDistanceCheck = currentX;
            moving = true;
        }
        else {
            prevDistanceCheck = _parent->get_position().x;
        }
    }

    

    _parent->get_components<PhysicsComponent>()[0]->move(dir * _speed * dt);
}

EnemyMovementComponent::EnemyMovementComponent(Entity* p, std::shared_ptr<Entity> target)
    : _speed(param::enemy_speed), pEnemyTarget(target), Component(p) {}

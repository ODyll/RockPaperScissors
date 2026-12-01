#include "physics_cmps.hpp"
#include "game_parameters.hpp"
#include "game_system.hpp"

using gs = GameSystem;
using param = Parameters;

// Physics
void PhysicsComponent::update(const float& dt) {
    _velocity_y += param::gravity * dt;
    move(0.0f, _velocity_y * dt);
}

// Player jump
void PhysicsComponent::jump() {
    static sf::Clock jump_clock;
    if (_velocity_y == 0.0f && jump_clock.getElapsedTime().asSeconds() > 0.1f) {
        _velocity_y = -param::player_jump;
        jump_clock.restart();
    }
}

// Initialises the component.
PhysicsComponent::PhysicsComponent(Entity* p, Map* map)
    : _velocity_y(0.0f), _map(map), Component(p) {}

// Checks if the proposed move is valid.
bool PhysicsComponent::valid_move(const sf::Vector2f& pos) {
    float rDown = param::player_size / 2;
    float rUp = param::player_size / 2 * 0.6;
    float rLeft = param::player_size / 2 * 0.6;
    float rRight = param::player_size / 2 * 0.6;


    sf::Vector2f centre(pos.x, pos.y);

    if (
        _map->isSolid({ centre.x - rLeft, centre.y - rUp }) ||
        _map->isSolid({ centre.x + rRight, centre.y - rUp }) ||
        _map->isSolid({ centre.x - rLeft, centre.y + rDown }) ||
        _map->isSolid({ centre.x + rRight, centre.y + rDown }) ||
        _map->isSolid({ centre.x, centre.y - rUp }) ||
        _map->isSolid({ centre.x, centre.y + rDown }) ||
        _map->isSolid({ centre.x - rLeft, centre.y }) ||
        _map->isSolid({ centre.x + rRight, centre.y })
        ) {
        return false;
    }
    return true;
}

// Moves the component's parent.
void PhysicsComponent::move(const sf::Vector2f& p) {
    auto new_pos = _parent->get_position() + p;
    if (valid_move(new_pos)) {
        _parent->set_position(new_pos);
    } else if (_velocity_y > 0.0f) {
        _velocity_y = 0.0f;
    }
}

// Moves the component's parent.
void PhysicsComponent::move(float x, float y) {
    move(sf::Vector2f(x, y));
}

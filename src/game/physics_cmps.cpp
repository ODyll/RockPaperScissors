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

// Initialises the component.
PhysicsComponent::PhysicsComponent(Entity* p)
    : _velocity_y(0.0f), Component(p) {}

// Checks if the proposed move is valid.
bool PhysicsComponent::valid_move(const sf::Vector2f& pos) {
    if (pos.y < 0.0f || pos.y > param::game_height) {
        return false;
    }
    return true;
}

// Moves the component's parent.
void PhysicsComponent::move(const sf::Vector2f& p) {
    auto new_pos = _parent->get_position() + p;
    if (valid_move(new_pos)) {
        _parent->set_position(new_pos);
    }
}

// Moves the component's parent.
void PhysicsComponent::move(float x, float y) {
    move(sf::Vector2f(x, y));
}
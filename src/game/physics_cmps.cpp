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
    if (onGround) {
        _velocity_y = -param::player_jump;
        onGround = false;
    }
}

// Initialises the component.
PhysicsComponent::PhysicsComponent(Entity* p, Map* map, float hitboxScale)
    : _velocity_y(0.0f), _map(map), Component(p) {
    rDown = param::player_size / 2 * hitboxScale;
    rUp = param::player_size / 2 * 0.6 * hitboxScale;
    rLeft = param::player_size / 2 * 0.6 * hitboxScale;
    rRight = param::player_size / 2 * 0.6 * hitboxScale;
}
// Checks if the proposed move is valid.
bool PhysicsComponent::valid_move(const sf::Vector2f& pos) {
    sf::Vector2f centre(pos.x, pos.y);

    if (
        _map->isSolid({ centre.x - rLeft, centre.y - rUp }) ||
        _map->isSolid({ centre.x + rRight, centre.y - rUp }) ||
        _map->isSolid({ centre.x - rLeft, centre.y + rDown}) ||
        _map->isSolid({ centre.x + rRight, centre.y + rDown}) ||
        _map->isSolid({ centre.x, centre.y - rUp }) ||
        _map->isSolid({ centre.x, centre.y + rDown}) ||
        _map->isSolid({ centre.x - rLeft, centre.y }) ||
        _map->isSolid({ centre.x + rRight, centre.y })
        ) {
        return false;
    }
    return true;
}

void PhysicsComponent::pass() {
    sf::Vector2f currentPos = _parent->get_position();
    if (onGround &&
        (_map->isSemiSolid({ currentPos.x, currentPos.y + rDown + 1}) 
        || _map->isSemiSolid({ currentPos.x - rLeft, currentPos.y + rDown + 1 })
        || _map->isSemiSolid({ currentPos.x + rRight, currentPos.y + rDown + 1 }))
        && !_map->isSolid({currentPos.x, currentPos.y + rDown})
        && !_map->isSolid({ currentPos.x - rLeft, currentPos.y + rDown })
        && !_map->isSolid({ currentPos.x + rRight, currentPos.y + rDown })) {
        currentPos.y += 1;
        _parent->set_position(currentPos);
        onGround = false;
    }
}

// Moves the component's parent.
void PhysicsComponent::move(const sf::Vector2f& movement) {
    sf::Vector2f currentPos = _parent->get_position();

    // Horizontal movement
    sf::Vector2f horizontalPos(
        currentPos.x + movement.x,
        currentPos.y
    );

    if (valid_move(horizontalPos)) {
        currentPos.x = horizontalPos.x;
    }
    else if (movement.x != 0 && valid_move({ horizontalPos.x, horizontalPos.y - 0.1f })) {
    currentPos.x = horizontalPos.x;
    currentPos.y -= 0.1f;
}
    else {
        float pixelStep = 0;

        if (movement.x > 0) {
            pixelStep = 1;
        }
        else {
            pixelStep = -1;
        }

        //Checks how many pixels closer we can get to a wall then sets the position as close as possible
        while (true) {
            float nextX = currentPos.x + pixelStep;

            if (!valid_move({ nextX, currentPos.y })) {
                break;
            }

            currentPos.x = nextX;
        }
    }


    // Vertical movement
    sf::Vector2f verticalPos(
        currentPos.x,
        currentPos.y + movement.y
    );


    //Landing logic for semisolids
    float nextBasePos = verticalPos.y + rDown;
    float platformTop = 0;


    bool checkSemiSolid = false;
    if (movement.y > 0.0f) {
        int tileY = static_cast<int>(nextBasePos / _map->getCellSize());
        platformTop = tileY * _map->getCellSize();

        checkSemiSolid =
            currentPos.y + rDown <= platformTop &&
            nextBasePos >= platformTop &&
            (_map->isSemiSolid({ currentPos.x, platformTop }) ||
            _map->isSemiSolid({ currentPos.x - rLeft, platformTop }) || 
            _map->isSemiSolid({ currentPos.x + rRight, platformTop }));
    }

    if (checkSemiSolid) {
        
        currentPos.y = platformTop - rDown;
        onGround = true;
        _velocity_y = 0.0f;
    }

    //Landing logic for solids
    else if (valid_move(verticalPos)) {
        currentPos.y = verticalPos.y;

        if (movement.y > 0.0f) {
            onGround = false;
        }
    }
    else {
        if (movement.y > 0.0f) {
            onGround = true;
        }

        _velocity_y = 0.0f;
    }

    _parent->set_position(currentPos);
}

// Moves the component's parent.
void PhysicsComponent::move(float x, float y) {
    move(sf::Vector2f(x, y));
}

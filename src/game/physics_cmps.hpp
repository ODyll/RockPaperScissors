#pragma once
#include "ecm.hpp"
#include "map.hpp"
#include "game_parameters.hpp"

// A component to control physics
class PhysicsComponent : public Component {
protected:
	float _velocity_y = 0.0f;
	Map* _map;
	bool valid_move(const sf::Vector2f&);

	bool passing = false;
	bool onGround = true;
	int maxJumps = Parameters::maxJumps;
	int remainingJumps = maxJumps;
	float rDown;
	float rUp;
	float rLeft;
	float rRight;

public:
	// Player jump
	void jump();
	// Will check the keyboard and move the component's parent.
	void update(const float&) override;
	// Moves the component's parent.
	void move(const sf::Vector2f&);
	//Passes the component through semisolids
	void pass(const sf::Vector2f&);
	// Moves the component's parent.
	void move(float x, float y);
	// Component does not need rendered.
	void render() override {}
	// Used to create the component for an entity
	explicit PhysicsComponent(Entity* p, Map* map, float hitboxScale = 1.0f);

	PhysicsComponent() = delete;
};

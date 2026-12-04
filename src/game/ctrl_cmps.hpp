#pragma once
#include "ecm.hpp"
#include "helper.hpp"

// A component to allow basic movement behaviour
class KeyboardMovementComponent : public Component {
protected:
	// Speed we can travel
	float _speed;
public:
	// Will check the keyboard and move the component's parent.
	void update(const float&) override;
	// Moves the component's parent.
	void move(const sf::Vector2f&);
	// Moves the component's parent.
	void move(float x, float y);
	// Component does not need rendered.
	void render() override {}
	// Used to create the component for an entity
	explicit KeyboardMovementComponent(Entity* p);

	KeyboardMovementComponent() = delete;
};

// A component to allow basic movement behaviour for enemies
class EnemyMovementComponent : public Component {
protected:
	// Speed we can travel
	float _speed;
public:
	// Will check the keyboard and move the component's parent.
	void update(const float&) override;
	//Makes the component pass through a semisolid
	void pass();
	// Moves the component's parent.
	void move(const sf::Vector2f&);
	// Moves the component's parent.
	void move(float x, float y);
	// Component does not need rendered.
	void render() override {}
	// Used to create the component for an entity
	explicit EnemyMovementComponent(Entity* p, std::shared_ptr<Entity> player);

	// Timer for jumping/passing peeps
	float timer = 0.f;
	bool moving = false;
	float prevDistanceCheck = 0.f;

	EnemyMovementComponent() = delete;

private:
	std::shared_ptr<Entity> pEnemyTarget;
};

#pragma once 
#include <SFML/Graphics.hpp>

class Camera
{
public:
	Camera();

	sf::Vector2f position;
	void move(float x, float y);
	void setPosition(sf::Vector2f newPosition);

	

private:
	sf::View view;
	bool initialised = false;
};
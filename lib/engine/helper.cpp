#include "helper.hpp"
#include <math.h>

int randonNum(int max) {
  return rand() % max;
}

float distanceBetweenVecs(sf::Vector2f vecA, sf::Vector2f vecB) {
  sf::Vector2f difference = vecB - vecA;

  return std::hypot(difference.x, difference.y);
}

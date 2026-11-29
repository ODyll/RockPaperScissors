#pragma once
#include "../../lib/engine/Engine.hpp"
#include "camera.hpp"

class Game : public Engine {
public:
  Game(sf::VideoMode res, const char* title);

  void run();

private:
  bool pGameEnded = false;
};

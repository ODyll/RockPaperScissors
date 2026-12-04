#pragma once
#include <string.h>

// Enum to hold enemy types
enum enemyType { Rock, Paper, Scissors, Boss };

// Struct to hold enemy details like the room they are part of and the type.
struct enemyDetails {
  sf::Vector2f pos;
  enemyType type;
  int health;
  int room; // Not currently used
};

// Vector of Enemies
const std::vector<enemyDetails> enemies = {
  {{835.307f, 485.f}, Rock, 60, 1},
  {{1107.19f, 525.f}, Paper, 60, 1},
  {{1335.f, 445.f}, Scissors, 60, 1},
  {{1083.85f, 325.989f}, Rock, 60, 1},
  {{1298.76f, 125.f}, Paper, 60, 1},
  {{1563.81f, 245.608f}, Scissors, 60, 1},
  {{1838.71f, 365.f}, Rock, 60, 1},
  {{2078.48f, 245.692f}, Paper, 60, 1},
  {{2045.82f, 525.f}, Scissors, 60, 1},
  {{1660.82f, 645.575f}, Rock, 60, 1},
  {{1753.28f, 845.f}, Paper, 60, 1},
  {{1940.11f, 1085.f}, Scissors, 60, 1},
  {{1629.68f, 1365.93f}, Rock, 60, 1},
  {{1662.59f, 1205.f}, Paper, 60, 1},
  {{1950.04f, 1245.f}, Scissors, 60, 1},
  //{{2732.62f, 1244.05f}, Boss, 60, 1}
};

struct gameText {
  std::string txt;
  sf::Vector2f pos;
};

// Put game text here
const std::vector<gameText> gameMessages = {
  {"Rock, Paper, Scissors!" , {336.475f, 600.935f}},
  {"1 = Rock, 2 = Paper, 3 = Scissors" , {457.271f, 360.538f}},
  {"Good luck!" , {479.78f, 203.767f}},
  {"You win!" , {2532.62f, 1244.05f}}
};

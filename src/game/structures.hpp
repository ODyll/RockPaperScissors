#pragma once
#include <string.h>

// Enum to hold enemy types
enum enemyType { Rock, Paper, Scissors, Boss };

// Struct to hold enemy details like the room they are part of and the type.
struct enemyDetails {
  sf::Vector2f pos;
  enemyType type;
  int health;
  int room;
};

// Vector of Enemies
const std::vector<enemyDetails> enemies = {
    // Room 1
    {{192.422f, 644.992f}, Rock, 60, 1},
    {{550.505f, 644.992f}, Paper, 100, 1},
    {{1796.31f, 1244.71f}, Boss, 200, 4},
    {{101.283f, 485.f}, Rock, 60, 1},
    {{70.8829f, 205.758f}, Paper, 60, 1},
    {{844.3f, 245.774f}, Scissors, 60, 1},
    {{1144.23f, 365.f}, Paper, 60, 1},
    
};

struct gameText {
  std::string txt;
  sf::Vector2f pos;
};

// Put game text here
const std::vector<gameText> gameMessages = {
  {"1. Rock 2. Paper 3. Scissors" , {425.803f, 200.072f}},
  {"Don't lose!" , {425.803f, 250.072f}},
};

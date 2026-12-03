#pragma once
#include "ecm.hpp"
#include "graphics_cmps.hpp"

class Player;

class Hud : public Entity {
private:
  sf::Vector2f pPos;
  int pFontSize = 28;
  int pElementGap = 15;

  std::shared_ptr<Player> pPlayer;
  std::shared_ptr<TextComponent> pScoreText;
  std::shared_ptr<TextComponent> pHpText;
  std::shared_ptr<sf::Font> pFont;

  int scoreValue = 0;
  int healthValue = 0;

public:
  Hud(
    std::shared_ptr<Player> player,
    sf::Vector2f position,
    int fontSize,
    int elementGap,
    std::shared_ptr<sf::Font> font
  );

  bool isAlive();

  void updateScore(int score);
  void updateHealth(int health);

  void update(const float &dt) override;
};

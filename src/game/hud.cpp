#include "hud.hpp"

Hud::Hud(std::shared_ptr<Player> player, sf::Vector2f position, int fontSize, int elementGap, std::shared_ptr<sf::Font> font)
:
  pPlayer(player),
  pPos(position),
  pFontSize(fontSize),
  pElementGap(elementGap),
  pFont(font)
{
  pScoreText = add_component<TextComponent>(
    *pFont,
    "Score: " + std::to_string(scoreValue),
    fontSize, sf::Color::White, pPos.x, pPos.y, false, true
  );

  pHpText = add_component<TextComponent>(
    *pFont,
    "HP: ",
    fontSize, sf::Color::White, pPos.x, pPos.y + pElementGap, false, true
  );
}

void Hud::update(const float &dt) {
  Entity::update(dt);
}

bool Hud::isAlive() {
  if (pHpText && pScoreText) {
    return true;
  } else {
    return false;
  }
}

void Hud::updateHealth(int health) {
  pHpText->updateText("HP: " + std::to_string(health));
}

void Hud::updateScore(int score) {
  pScoreText->updateText("Score: " + std::to_string(score));
}

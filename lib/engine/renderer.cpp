#include "renderer.hpp"
#include <queue>

static sf::RenderWindow *rw;
static std::queue<const sf::Drawable *> sprites;
static std::queue<const sf::Drawable *> ui;

void Renderer::initialise(sf::RenderWindow &r) { rw = &r; }

sf::RenderWindow &Renderer::get_window() { return *rw; }

void Renderer::shutdown() {
  while (!sprites.empty())
    sprites.pop();
}


void Renderer::update(const float &) {}

void Renderer::render() {
  if (rw == nullptr) {
    throw("No render window set! ");
  }
  while (!sprites.empty()) {
    rw->draw(*sprites.front());
    sprites.pop();
  }

  // Check whether UI queue is empty.
  if (!ui.empty()) {
    // Saves current view
    sf::View prevView = rw->getView();

    // Sets default view
    rw->setView(rw->getDefaultView());

    // Works through queue
    while (!ui.empty()) {
      rw->draw(*ui.front());
      ui.pop();
    }

    // Changes view to old view
    rw->setView(prevView);
  }
}

void Renderer::queue(const sf::Drawable *s) { sprites.push(s); }

void Renderer::queueUi(const sf::Drawable *s) {
  ui.push(s);
}

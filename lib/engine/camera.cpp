#include "camera.hpp"
#include "renderer.hpp"

// Constructor for Camera
Camera::Camera() {

}

// Moves camera relative to current position
void Camera::move(float x, float y) {
    if (!initialised) {
        view = Renderer::get_window().getDefaultView();
        position = view.getCenter();
        initialised = true;
    }

    float newX = position.x + x;
    float newY = position.y + y;

    if (newX >= 0.f && newX <= 1360.f)
        position.x = newX;

    if (newY >= 0.f && newY <= 1360.f)
        position.y = newY;

    view.setCenter(position);
    Renderer::get_window().setView(view);
}

// Sets camera position
void Camera::setPosition(sf::Vector2f newPosition) {
    if (!initialised) {
        view = Renderer::get_window().getDefaultView();
        position = view.getCenter();
        initialised = true;
    }
    position = newPosition;

    view.setCenter(position);
    Renderer::get_window().setView(view);
}


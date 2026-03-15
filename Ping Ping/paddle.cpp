#include "paddle.h"
#include <SFML/Graphics.hpp>

Paddle::Paddle(float x, float y) {
    shape.setSize({20, 150});
    shape.setOrigin(shape.getSize() / 2.f);
    shape.setFillColor(sf::Color::White);
    shape.setPosition({x, y});
}

void Paddle::moveUp(float dt) {
    shape.move({0, -speed * dt});
}

void Paddle::moveDown(float dt) {
    shape.move({0, speed * dt});
}

const sf::RectangleShape& Paddle::getShape() {
    return shape;
}

void Paddle::draw(sf::RenderWindow& window) {
    window.draw(shape);
}
sf::FloatRect Paddle::getGlobalBounds() const
{
    return shape.getGlobalBounds();
}


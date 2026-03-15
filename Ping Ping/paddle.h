#pragma once
#include <SFML/Graphics.hpp>

class Paddle {
    private:
        sf::RectangleShape shape;
        float speed = 250.f;

    public:
        Paddle(float x, float y);

        void moveUp(float dt);
        void moveDown(float dt);
        void setPosition(sf::Vector2f pos) { shape.setPosition(pos); }
        void draw(sf::RenderWindow& window);
        const sf::RectangleShape& getShape();
        sf::FloatRect getGlobalBounds() const;
};
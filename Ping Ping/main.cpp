#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <random>
#include "paddle.h"
#include "ball.h"

#define PI 3.14159265
using namespace sf;
using namespace std;

int contador1 = 0;
int contador2 = 0;

bool started = false;

float angleDist(mt19937& gen)
{
    uniform_real_distribution<float> angleDist(0.0f, 360.f);
    float angle = angleDist(gen);
    if(angle > 80.f && angle < 100.f)
    {
        return angleDist(gen);
    }
    if(angle > 260.f && angle < 280.f)
    {
        return angleDist(gen);
    }
    return angle;
}

int main()
{
    random_device rd;
    mt19937 gen(rd());
    RenderWindow window(VideoMode({800, 600}), "SFML works!");
    Paddle paddle1(0, window.getSize().y / 2.f);
    Paddle paddle2(window.getSize().x, window.getSize().y / 2.f);
    Ball ball(window.getSize().x / 2.f, window.getSize().y / 2.f);
    Font font("C:/Windows/Fonts/arial.ttf");
    Text score1(font, to_string(contador1), 80);
    Text score2(font, to_string(contador2), 80);
    score1.setPosition({window.getSize().x / 4.f, 20});
    score2.setPosition({window.getSize().x * 3.f / 4.f, 20});

    Clock clock;
    Clock temp;

    ball.start(angleDist(gen), PI);

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        while (auto event = window.pollEvent())
        {
            if (event->is<Event::Closed>()) {
                window.close();
            }
              
        }
        

        if (Keyboard::isKeyPressed(Keyboard::Key::W))
        {
            paddle1.moveUp(dt);
            if(paddle1.getShape().getPosition().y - paddle1.getShape().getSize().y / 2.f <= 0)
            {
                paddle1.setPosition({paddle1.getShape().getPosition().x, paddle1.getShape().getSize().y / 2.f});
            }
        }
        if (Keyboard::isKeyPressed(Keyboard::Key::S))
        {
            paddle1.moveDown(dt);
            if(paddle1.getShape().getPosition().y + paddle1.getShape().getSize().y / 2.f >= window.getSize().y)
            {
                paddle1.setPosition({paddle1.getShape().getPosition().x, window.getSize().y - paddle1.getShape().getSize().y / 2.f});
            }
        }
        if (Keyboard::isKeyPressed(Keyboard::Key::Up))
        {
            paddle2.moveUp(dt);
            if(paddle2.getShape().getPosition().y - paddle2.getShape().getSize().y / 2.f <= 0)
            {
                paddle2.setPosition({paddle2.getShape().getPosition().x, paddle2.getShape().getSize().y / 2.f});
            }
        }
        if (Keyboard::isKeyPressed(Keyboard::Key::Down))
        {
            paddle2.moveDown(dt);
            if(paddle2.getShape().getPosition().y + paddle2.getShape().getSize().y / 2.f >= window.getSize().y)
            {
                paddle2.setPosition({paddle2.getShape().getPosition().x, window.getSize().y - paddle2.getShape().getSize().y / 2.f});
            }
        }
        if(!started) {
            if(temp.getElapsedTime().asSeconds() >= 3.f) {
                ball.start(angleDist(gen), PI);
                started = true;
            }
        }
        
        if(started) {
            if(ball.getPosition().x + ball.getRadius() >= window.getSize().x || ball.getPosition().x - ball.getRadius() <= 0)
            {
                if(ball.getPosition().x + ball.getRadius() >= window.getSize().x) {
                    contador1++;
                    score1.setString(std::to_string(contador1));
                }
                else {
                    contador2++;
                    score2.setString(std::to_string(contador2));
                }
                ball.resetToCenter(window);
                temp.restart();
                started = false;
            }
            ball.update(dt, window);

            if (ball.getGlobalBounds().findIntersection(paddle1.getGlobalBounds()))
            { 
                ball.bounceX();

            }
            if (ball.getGlobalBounds().findIntersection(paddle2.getGlobalBounds()))
            {
                ball.bounceX();

            }
            
        }
        
        window.clear(Color(104, 178, 202));
        window.draw(score1);
        window.draw(score2);
        paddle1.draw(window);
        paddle2.draw(window);
        ball.draw(window);
        window.display();
    }

    return 0;
}
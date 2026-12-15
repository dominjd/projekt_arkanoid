#pragma once
#include <SFML/Graphics.hpp>
#include "Paletka.h"

class Pilka {
private:
    float x;
    float y;
    float vx;
    float vy;
    float radius;
    sf::CircleShape shape;

public:
    void reset(const sf::Vector2f& pos, const sf::Vector2f& vel);
    Pilka(float x, float y, float vx, float vy, float radius);

    void move();
    void bounceX();
    void bounceY();
    void collideWalls(float width, float height);
    bool collidePaddle(const Paletka& p);
    void draw(sf::RenderTarget& target);

    float getX() const;
    float getY() const;
    float getVx() const;
    float getVy() const;
    float getRadius() const;
};
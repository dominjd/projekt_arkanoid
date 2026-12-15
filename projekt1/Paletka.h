#pragma once
#include <SFML/Graphics.hpp>

class Paletka {
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

public:
    void setPosition(const sf::Vector2f& pos);
    Paletka(float x, float y, float szerokosc, float wysokosc, float predkosc);

    void moveLeft();
    void moveRight();
    void clampToBounds(float width);
    void draw(sf::RenderTarget& target);

    float getX() const;
    float getY() const;
    float getSzerokosc() const;
    float getWysokosc() const;
};
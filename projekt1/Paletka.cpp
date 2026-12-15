#include "Paletka.h"

Paletka::Paletka(float x, float y, float szerokosc, float wysokosc, float predkosc)
    : x(x), y(y), szerokosc(szerokosc), wysokosc(wysokosc), predkosc(predkosc) {
    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Red);
}

void Paletka::moveLeft() {
    x -= predkosc;
    shape.setPosition({x, y});
}

void Paletka::moveRight() {
    x += predkosc;
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float width) {
    if (x - szerokosc / 2.f < 0.f) {
        x = szerokosc / 2.f;
    }
    if (x + szerokosc / 2.f > width) {
        x = width - szerokosc / 2.f;
    }
    shape.setPosition({x, y});
}

void Paletka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}

float Paletka::getX() const { return x; }
float Paletka::getY() const { return y; }
float Paletka::getSzerokosc() const { return szerokosc; }
float Paletka::getWysokosc() const { return wysokosc; }

void Paletka::setPosition(const sf::Vector2f& pos) {
    x = pos.x;
    y = pos.y;
    shape.setPosition({x, y}); 
}
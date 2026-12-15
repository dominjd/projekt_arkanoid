#include "Pilka.h"
#include <cmath>

Pilka::Pilka(float x, float y, float vx, float vy, float radius)
    : x(x), y(y), vx(vx), vy(vy) {
    if (radius <= 0.f) {
        this->radius = 10.f;
    } else {
        this->radius = radius;
    }

    shape.setRadius(this->radius);
    shape.setOrigin({this->radius, this->radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Red);
}

void Pilka::move() {
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

void Pilka::bounceX() {
    vx = -vx;
}

void Pilka::bounceY() {
    vy = -vy;
}

void Pilka::collideWalls(float width, float height) {
    if (x - radius <= 0.f) {
        x = radius;
        bounceX();
    }
    if (x + radius >= width) {
        x = width - radius;
        bounceX();
    }
    if (y - radius <= 0.f) {
        y = radius;
        bounceY();
    }

    shape.setPosition({x, y});
}

bool Pilka::collidePaddle(const Paletka& p) {
    float palX = p.getX();
    float palY = p.getY();
    float palW = p.getSzerokosc();
    float palH = p.getWysokosc();

    bool wZakresieX = (x >= palX - palW / 2.f) && (x <= palX + palW / 2.f);
    bool dotykaGory = ((y + radius) >= (palY - palH / 2.f)) && ((y - radius) < (palY - palH / 2.f));

    if (wZakresieX && dotykaGory) {
        vy = -std::abs(vy);
        y = (palY - palH / 2.f) - radius;
        shape.setPosition({x, y});
        return true;
    }

    return false;
}

void Pilka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}

float Pilka::getX() const { return x; }
float Pilka::getY() const { return y; }
float Pilka::getVx() const { return vx; }
float Pilka::getVy() const { return vy; }
float Pilka::getRadius() const { return radius; }

void Pilka::reset(const sf::Vector2f& pos, const sf::Vector2f& vel) {
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({x, y}); 
}

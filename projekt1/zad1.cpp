#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Zadanie 1");

    sf::RectangleShape prostokat(sf::Vector2f(200.f, 150.f));
    prostokat.setFillColor(sf::Color::Red);
    prostokat.setPosition({300.f, 350.f});
    prostokat.setOutlineThickness(5.f);
    prostokat.setOutlineColor(sf::Color::White);

    sf::CircleShape kolo(50.f);
    kolo.setFillColor(sf::Color::Blue);
    kolo.setPosition({600.f, 50.f});
    kolo.setOutlineThickness(8.f);
    kolo.setOutlineColor(sf::Color::Yellow);

    sf::ConvexShape trojkat;
    trojkat.setPointCount(3);
    trojkat.setPoint(0, sf::Vector2f(300.f, 350.f));
    trojkat.setPoint(1, sf::Vector2f(400.f, 200.f));
    trojkat.setPoint(2, sf::Vector2f(500.f, 350.f));
    trojkat.setFillColor(sf::Color::Green);
    trojkat.setOutlineThickness(5.f);
    trojkat.setOutlineColor(sf::Color::Magenta);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        window.clear(sf::Color::Black);
        window.draw(prostokat);
        window.draw(kolo);
        window.draw(trojkat);
        window.display();
    }
    return 0;
}
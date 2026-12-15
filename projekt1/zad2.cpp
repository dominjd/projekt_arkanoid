#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Zadanie 2");


    sf::RectangleShape ziemia({800.f, 100.f}); 
    ziemia.setFillColor(sf::Color::Green);
    ziemia.setPosition({0.f, 500.f});

    sf::RectangleShape pien({40.f, 140.f});
    pien.setFillColor(sf::Color(150, 75, 0));
    pien.setPosition({580.f, 360.f});

    sf::CircleShape korona(70.f);
    korona.setFillColor(sf::Color::Green);
    korona.setPosition({530.f, 240.f});

    sf::RectangleShape prostokat(sf::Vector2f(200.f, 150.f));
    prostokat.setFillColor(sf::Color::Red);
    prostokat.setPosition({300.f, 350.f});
    prostokat.setOutlineThickness(5.f);
    prostokat.setOutlineColor(sf::Color::White);

    sf::CircleShape kolo(50.f);
    kolo.setFillColor(sf::Color::Yellow);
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
        window.clear(sf::Color(135,200,230));
        window.draw(prostokat);
        window.draw(kolo);
        window.draw(trojkat);
        window.draw(ziemia);
        window.draw(pien);
        window.draw(korona);

        window.display();
    }
    return 0;
}
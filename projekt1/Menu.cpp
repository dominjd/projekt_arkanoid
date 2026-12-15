#include "Menu.h"
#include <fstream>
#include <iostream>

Menu::Menu(float width, float height) {
    std::ifstream file("C:/Windows/Fonts/arial.ttf", std::ios::binary | std::ios::ate);
    if (!file) {
        std::cout << "BLAD: Nie udalo sie otworzyc pliku czcionki!\n";
        return;
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);
    fontData.resize(static_cast<size_t>(size));
    if (!file.read(fontData.data(), size)) {
        std::cout << "BLAD: Nie udalo sie wczytac danych czcionki!\n";
        return;
    }

    if (!font.openFromMemory(fontData.data(), fontData.size())) {
        std::cout << "BLAD: SFML nie przetworzyl czcionki!\n";
        return;
    }

    menu.reserve(MAX_LICZBA_POZIOMOW);

    sf::Text t1(font, "Nowa gra", 30);
    t1.setFillColor(sf::Color::Cyan);
    t1.setStyle(sf::Text::Bold);
    t1.setPosition({width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 1.f});
    menu.push_back(std::move(t1));

    sf::Text t2(font, "Wczytaj gre", 30);
    t2.setFillColor(sf::Color::White);
    t2.setPosition({width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 2.f});
    menu.push_back(std::move(t2));

    sf::Text t3(font, "Ostatnie wyniki", 30);
    t3.setFillColor(sf::Color::White);
    t3.setPosition({width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 3.f});
    menu.push_back(std::move(t3));

    sf::Text t4(font, "Wyjscie", 30);
    t4.setFillColor(sf::Color::White);
    t4.setPosition({width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 4.f});
    menu.push_back(std::move(t4));
}

void Menu::draw(sf::RenderWindow& window) {
    for (size_t i = 0; i < menu.size(); i++) {
        window.draw(menu[i]);
    }
}

void Menu::przesunG() {
    if (!menu.empty() && selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW) {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem--;
        if (selectedItem < 0)
            selectedItem = MAX_LICZBA_POZIOMOW - 1;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}

void Menu::przesunD() {
    if (!menu.empty() && selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW) {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem++;
        if (selectedItem >= MAX_LICZBA_POZIOMOW)
            selectedItem = 0;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}
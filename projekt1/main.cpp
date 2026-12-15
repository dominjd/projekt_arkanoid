#include <SFML/Graphics.hpp>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "Menu.h"
#include "Game.h"
#include "GameState.h"

enum class AppState { Menu, Playing, Scores, Exiting };

void zapiszWynik(int wynik) {
    std::ofstream file("wyniki.txt", std::ios::app);
    if (file.is_open()) {
        file << wynik << "\n";
    }
}

std::vector<int> wczytajOstatnieWyniki(size_t limit = 5) {
    std::vector<int> wszystkie;
    std::ifstream file("wyniki.txt");
    int w;
    while (file >> w) {
        wszystkie.push_back(w);
    }

    std::vector<int> ostatnie;
    for (auto it = wszystkie.rbegin(); it != wszystkie.rend() && ostatnie.size() < limit; ++it) {
        ostatnie.push_back(*it);
    }
    return ostatnie;
}

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    sf::Texture bgTexture;
    if (!bgTexture.loadFromFile("kot.png")) {
        std::cout << "BLAD: Nie udalo sie wczytac kot.png\n";
    }

    sf::Sprite bgSprite(bgTexture);
    sf::Vector2u texSize = bgTexture.getSize();
    if (texSize.x > 0 && texSize.y > 0) {
        bgSprite.setScale({
            800.f / static_cast<float>(texSize.x),
            600.f / static_cast<float>(texSize.y)
        });
    }
    bgSprite.setColor(sf::Color(160, 160, 160));

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    GameState snapshot;
    std::vector<int> ostatnieWyniki = wczytajOstatnieWyniki();

    // System powiadomień wyświetlanych bezpośrednio w oknie gry
    std::string komunikatTekst;
    sf::Color komunikatKolor = sf::Color::White;
    float komunikatTimer = 0.f;

    auto pokazKomunikat = [&](const std::string& tekst, sf::Color kolor, float czas = 2.0f) {
        komunikatTekst = tekst;
        komunikatKolor = kolor;
        komunikatTimer = czas;
    };

    AppState currentState = AppState::Menu;
    sf::Clock deltaClock;

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        if (komunikatTimer > 0.f) {
            komunikatTimer -= dt.asSeconds();
        }

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == AppState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        menu.przesunG();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        menu.przesunD();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        if (menu.getSelectedItem() == 0) {
                            game = Game();
                            currentState = AppState::Playing;
                            pokazKomunikat("NOWA GRA - POWODZENIA!", sf::Color::Cyan, 1.5f);
                        }
                        else if (menu.getSelectedItem() == 1) {
                            GameState loadedState;
                            if (loadedState.loadFromFile("zapis.txt")) {
                                game.loadState(loadedState);
                                currentState = AppState::Playing;
                                pokazKomunikat("GRA WCZYTANA!", sf::Color::Green, 2.0f);
                            }
                            else {
                                pokazKomunikat("BRAK PLIKU ZAPISU (zapis.txt)!", sf::Color(255, 90, 90), 2.5f);
                            }
                        }
                        else if (menu.getSelectedItem() == 2) {
                            ostatnieWyniki = wczytajOstatnieWyniki();
                            currentState = AppState::Scores;
                        }
                        else if (menu.getSelectedItem() == 3) {
                            currentState = AppState::Exiting;
                        }
                    }
                }
                else if (currentState == AppState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::P) {
                        snapshot = game.captureState();
                        pokazKomunikat(
                            "SNAPSHOT: Bloki=" + std::to_string(snapshot.getBlocks().size()) +
                            " | Zycia=" + std::to_string(snapshot.getLives()),
                            sf::Color::Yellow,
                            2.0f
                        );
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::F5 ||
                             keyPressed->scancode == sf::Keyboard::Scancode::S) {
                        GameState stateToSave = game.captureState();
                        if (stateToSave.saveToFile("zapis.txt")) {
                            pokazKomunikat("GRA ZAPISANA!", sf::Color::Green, 2.0f);
                        }
                        else {
                            pokazKomunikat("BLAD ZAPISU GRY!", sf::Color(255, 90, 90), 2.5f);
                        }
                    }
                }
                else if (currentState == AppState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    }
                }
            }
        }

        if (currentState == AppState::Exiting) {
            window.close();
        }
        else if (currentState == AppState::Playing) {
            game.update(dt);

            std::string gameMsg = game.consumeNotification();
            if (!gameMsg.empty()) {
                sf::Color msgColor = game.isGameOver()
                    ? (game.getLives() > 0 ? sf::Color::Green : sf::Color(255, 90, 90))
                    : sf::Color(255, 170, 60);
                pokazKomunikat(gameMsg, msgColor, game.isGameOver() ? 3.0f : 1.8f);
            }

            if (game.isGameOver()) {
                zapiszWynik(game.getScore());
                ostatnieWyniki = wczytajOstatnieWyniki();
                game = Game();
                currentState = AppState::Scores;
            }
        }

        window.clear(sf::Color(20, 20, 30));
        window.draw(bgSprite);

        if (currentState == AppState::Menu) {
            menu.draw(window);
        }
        else if (currentState == AppState::Playing) {
            game.render(window);

            // Lewy górny róg: Wynik
            sf::Text hudScore(menu.getFont(), "Wynik: " + std::to_string(game.getScore()), 22);
            hudScore.setFillColor(sf::Color::White);
            hudScore.setPosition({15.f, 10.f});
            window.draw(hudScore);

            // Środek górnego paska: Skróty klawiszowe
            sf::Text hudControls(menu.getFont(), "F5 - Zapis stanu gry  |  P - Snapshot", 16);
            hudControls.setFillColor(sf::Color(210, 210, 220));
            sf::FloatRect ctrlBounds = hudControls.getLocalBounds();
            hudControls.setPosition({(800.f - ctrlBounds.size.x) / 2.f - ctrlBounds.position.x, 14.f});
            window.draw(hudControls);

            // Prawy górny róg: Życia (tekst + 3 kółka)
            sf::Text hudLives(menu.getFont(), "Zycia:", 22);
            hudLives.setFillColor(sf::Color::White);
            hudLives.setPosition({625.f, 10.f});
            window.draw(hudLives);

            for (int i = 0; i < 3; ++i) {
                sf::CircleShape lifeIcon(8.f);
                lifeIcon.setPosition({705.f + static_cast<float>(i) * 24.f, 16.f});
                if (i < game.getLives()) {
                    lifeIcon.setFillColor(sf::Color(235, 65, 85));
                }
                else {
                    lifeIcon.setFillColor(sf::Color(60, 60, 70));
                }
                window.draw(lifeIcon);
            }
        }
        else if (currentState == AppState::Scores) {
            sf::Text title(menu.getFont(), "Ostatnie wyniki:", 34);
            title.setFillColor(sf::Color::Cyan);
            title.setStyle(sf::Text::Bold);
            title.setPosition({250.f, 80.f});
            window.draw(title);

            if (ostatnieWyniki.empty()) {
                sf::Text emptyText(menu.getFont(), "Brak zapisanych wynikow", 26);
                emptyText.setFillColor(sf::Color::White);
                emptyText.setPosition({250.f, 170.f});
                window.draw(emptyText);
            }
            else {
                for (size_t i = 0; i < ostatnieWyniki.size(); ++i) {
                    std::string line = std::to_string(i + 1) + ". " + std::to_string(ostatnieWyniki[i]) + " pkt";
                    sf::Text row(menu.getFont(), line, 28);
                    row.setFillColor(i == 0 ? sf::Color::Yellow : sf::Color::White);
                    row.setPosition({290.f, 160.f + static_cast<float>(i) * 45.f});
                    window.draw(row);
                }
            }

            sf::Text hint(menu.getFont(), "Nacisnij ESC, aby wrocic do menu", 20);
            hint.setFillColor(sf::Color(180, 180, 180));
            hint.setPosition({230.f, 500.f});
            window.draw(hint);
        }

        // Wyświetlanie aktywnego powiadomienia na ekranie
        if (komunikatTimer > 0.f && !komunikatTekst.empty()) {
            sf::Text bannerText(menu.getFont(), komunikatTekst, 24);
            bannerText.setFillColor(komunikatKolor);
            bannerText.setStyle(sf::Text::Bold);

            sf::FloatRect bounds = bannerText.getLocalBounds();
            float textX = (800.f - bounds.size.x) / 2.f - bounds.position.x;
            float textY = 445.f;
            bannerText.setPosition({textX, textY});

            sf::RectangleShape bannerBg({bounds.size.x + 36.f, bounds.size.y + 20.f});
            bannerBg.setFillColor(sf::Color(15, 15, 25, 210));
            bannerBg.setOutlineThickness(2.f);
            bannerBg.setOutlineColor(komunikatKolor);
            bannerBg.setPosition({(800.f - (bounds.size.x + 36.f)) / 2.f, textY - 6.f});

            window.draw(bannerBg);
            window.draw(bannerText);
        }

        window.display();
    }

    return 0;
}
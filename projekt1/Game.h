#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "GameState.h"

struct Particle {
    sf::RectangleShape shape;
    sf::Vector2f velocity;
    float lifetime;
    float maxLifetime;
};

class Game {
private:
    static constexpr float WIDTH = 800.f;
    static constexpr float HEIGHT = 600.f;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    std::vector<Particle> m_particles;
    int m_score = 0;
    int m_lives = 3;
    bool m_isGameOver = false;
    float m_respawnTimer = 0.f;
    std::string m_pendingNotification;

    void spawnParticles(sf::Vector2f center, sf::Color color, int count);

public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    bool isGameOver() const { return m_isGameOver; }
    int getScore() const { return m_score; }
    int getLives() const { return m_lives; }

    std::string consumeNotification();
    GameState captureState() const;
    void loadState(const GameState& state);
};
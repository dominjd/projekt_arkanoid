#include "Game.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <random>

Game::Game()
    : m_paletka(400.f, 550.f, 100.f, 20.f, 8.f),
      m_pilka(400.f, 300.f, 4.f, 3.f, 8.f) {

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float PRZERWA = 2.f;
    const float OFFSET_GORA = 50.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * PRZERWA) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + PRZERWA);
            float posY = OFFSET_GORA + y * (ROZMIAR_BLOKU_Y + PRZERWA);

            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(sf::Vector2f{posX, posY}, sf::Vector2f{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}, L);
        }
    }
}

void Game::spawnParticles(sf::Vector2f center, sf::Color color, int count) {
    static std::mt19937 rng{std::random_device{}()};
    std::uniform_real_distribution<float> angleDist(0.f, 6.283185f);
    std::uniform_real_distribution<float> speedDist(60.f, 240.f);
    std::uniform_real_distribution<float> lifeDist(0.22f, 0.40f);

    for (int i = 0; i < count; ++i) {
        float angle = angleDist(rng);
        float speed = speedDist(rng);
        float life = lifeDist(rng);

        Particle p;
        p.shape.setSize({5.f, 5.f});
        p.shape.setOrigin({2.5f, 2.5f});
        p.shape.setPosition(center);
        p.shape.setFillColor(color);
        p.velocity = {std::cos(angle) * speed, std::sin(angle) * speed};
        p.lifetime = life;
        p.maxLifetime = life;

        m_particles.push_back(std::move(p));
    }
}

void Game::update(sf::Time dt) {
    float dtSec = dt.asSeconds();

    // Aktualizacja lecących odłamków (działa nawet podczas pauzy po utracie życia)
    for (auto& p : m_particles) {
        p.lifetime -= dtSec;
        p.velocity.y += 380.f * dtSec; // lekka grawitacja
        p.shape.move({p.velocity.x * dtSec, p.velocity.y * dtSec});

        float ratio = std::max(0.f, p.lifetime / p.maxLifetime);
        sf::Color c = p.shape.getFillColor();
        c.a = static_cast<std::uint8_t>(255.f * ratio);
        p.shape.setFillColor(c);
    }

    m_particles.erase(
        std::remove_if(m_particles.begin(), m_particles.end(), [](const Particle& p) {
            return p.lifetime <= 0.f;
        }),
        m_particles.end()
    );

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    if (m_respawnTimer > 0.f) {
        m_respawnTimer -= dtSec;
        return;
    }

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);
    m_pilka.collidePaddle(m_paletka);

    sf::FloatRect pilkaBounds(
        {m_pilka.getX() - m_pilka.getRadius(), m_pilka.getY() - m_pilka.getRadius()},
        {m_pilka.getRadius() * 2.f, m_pilka.getRadius() * 2.f}
    );

    for (auto& blok : m_bloki) {
        if (!blok.isDestroyed() && pilkaBounds.findIntersection(blok.getGlobalBounds()).has_value()) {
            sf::FloatRect b = blok.getGlobalBounds();
            sf::Vector2f center{b.position.x + b.size.x * 0.5f, b.position.y + b.size.y * 0.5f};

            int hpBeforeHit = blok.getHP();
            sf::Color sparkColor = (hpBeforeHit >= 3) ? sf::Color(255, 90, 90)
                                 : (hpBeforeHit == 2) ? sf::Color(255, 210, 70)
                                                      : sf::Color(90, 210, 255);

            blok.trafienie();
            m_pilka.bounceY();
            m_score += 10;

            // Większy wybuch odłamków przy zniszczeniu klocka, mniejszy przy samym obiciu
            spawnParticles(center, sparkColor, blok.isDestroyed() ? 12 : 4);
            break;
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(), [](const Stone& b) {
            return b.isDestroyed();
        }),
        m_bloki.end()
    );

    if (m_pilka.getY() + m_pilka.getRadius() > HEIGHT) {
        m_lives--;
        if (m_lives <= 0) {
            m_lives = 0;
            m_isGameOver = true;
            m_pendingNotification = "KONIEC GRY! Wynik: " + std::to_string(m_score) + " pkt";
        }
        else {
            m_paletka.setPosition({400.f, 550.f});
            m_pilka.reset({400.f, 300.f}, {4.f, 3.f});
            m_respawnTimer = 0.8f;
            m_pendingNotification = "STRATA ZYCIA! Pozostalo: " + std::to_string(m_lives);
        }
    }

    if (m_bloki.empty()) {
        m_isGameOver = true;
        m_pendingNotification = "WYGRANA! Wynik: " + std::to_string(m_score) + " pkt";
    }
}

void Game::render(sf::RenderTarget& target) {
    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }
    for (const auto& p : m_particles) {
        target.draw(p.shape);
    }
    m_paletka.draw(target);
    m_pilka.draw(target);
}

std::string Game::consumeNotification() {
    std::string msg = m_pendingNotification;
    m_pendingNotification.clear();
    return msg;
}

GameState Game::captureState() const {
    return GameState(m_paletka, m_pilka, m_bloki, m_score, m_lives);
}

void Game::loadState(const GameState& state) {
    state.apply(m_paletka, m_pilka, m_bloki);
    m_particles.clear();
    m_isGameOver = false;
    m_respawnTimer = 0.f;
    m_score = state.getScore();
    m_lives = state.getLives();
}
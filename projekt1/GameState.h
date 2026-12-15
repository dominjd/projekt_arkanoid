#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;
    int score = 0;
    int lives = 3;

public:
    GameState() = default;
    GameState(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki, int currentScore = 0, int currentLives = 3);

    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki, int currentScore = 0, int currentLives = 3);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones) const;

    const sf::Vector2f& getPaddlePosition() const { return paddlePosition; }
    const sf::Vector2f& getBallPosition() const { return ballPosition; }
    const sf::Vector2f& getBallVelocity() const { return ballVelocity; }
    const std::vector<BlockData>& getBlocks() const { return blocks; }
    int getScore() const { return score; }
    int getLives() const { return lives; }
};
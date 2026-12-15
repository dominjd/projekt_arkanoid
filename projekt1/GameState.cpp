#include "GameState.h"
#include <fstream>

GameState::GameState(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki, int currentScore, int currentLives) {
    capture(paletka, pilka, bloki, currentScore, currentLives);
}

void GameState::capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki, int currentScore, int currentLives) {
    paddlePosition = {paletka.getX(), paletka.getY()};
    ballPosition = {pilka.getX(), pilka.getY()};
    ballVelocity = {pilka.getVx(), pilka.getVy()};
    score = currentScore;
    lives = currentLives;

    blocks.clear();
    blocks.reserve(bloki.size());

    for (const auto& blok : bloki) {
        if (!blok.isDestroyed()) {
            sf::Vector2f pos = blok.getGlobalBounds().position;
            blocks.push_back({pos.x, pos.y, blok.getHP()});
        }
    }
}

bool GameState::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto& block : blocks) {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file << "SCORE " << score << "\n";
    file << "LIVES " << lives << "\n";

    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    std::string label;

    if (!(file >> label >> paddlePosition.x >> paddlePosition.y) || label != "PADDLE") {
        return false;
    }

    if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y) || label != "BALL") {
        return false;
    }

    int blocksCount = 0;
    if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT" || blocksCount < 0) {
        return false;
    }

    blocks.clear();
    blocks.reserve(static_cast<size_t>(blocksCount));

    for (int i = 0; i < blocksCount; ++i) {
        float x, y;
        int hp;
        if (!(file >> x >> y >> hp)) {
            return false;
        }
        blocks.push_back({x, y, hp});
    }

    score = 0;
    lives = 3;
    while (file >> label) {
        if (label == "SCORE") {
            file >> score;
        }
        else if (label == "LIVES") {
            file >> lives;
        }
    }

    file.close();
    return true;
}

void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones) const {
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);

    stones.clear();
    stones.reserve(blocks.size());

    const float WIDTH = 800.f;
    const int ILOSC_KOLUMN = 6;
    const float PRZERWA = 2.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * PRZERWA) / ILOSC_KOLUMN;
    const float ROZMIAR_BLOKU_Y = 25.f;
    sf::Vector2f size(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);

    for (const auto& data : blocks) {
        stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
    }
}
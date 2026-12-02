#include "Game.h"
#include <cstddef>
#include <fstream>
#include <sstream>
#include <string>

namespace {
std::ifstream openAssetFile(const std::string& filename) {
    std::ifstream file("assets/" + filename);
    if (!file.is_open()) {
        file.open("../assets/" + filename);
    }
    return file;
}

std::vector<std::string> splitLine(const std::string& line, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, delimiter)) {
        if (!item.empty() && item.back() == '\r') {
            item.pop_back();
        }
        tokens.push_back(item);
    }
    return tokens;
}
}  // namespace

Game::Game(const std::string& playerFile, const std::string& boonsFile, const std::string& roomsFile)
    : initialHero_("Default", 100, 10) {
    loadPlayer(playerFile);
    loadBoons(boonsFile);
    loadRooms(roomsFile);
}

void Game::loadPlayer(const std::string& filename) {
    std::ifstream file = openAssetFile(filename);
    std::string line;
    if (std::getline(file, line) && !line.empty()) {
        auto parts = splitLine(line, '|');
        if (parts.size() >= 3) {
            initialHero_ = Player(parts[0], std::stoi(parts[1]), std::stoi(parts[2]));
        }
    }
}

void Game::loadBoons(const std::string& filename) {
    std::ifstream file = openAssetFile(filename);
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        auto parts = splitLine(line, '|');
        if (parts.size() >= 4) {
            availableBoons_.emplace_back(
                parts[0], parts[1], std::stoi(parts[2]), std::stoi(parts[3]));
        }
    }
}

void Game::loadRooms(const std::string& filename) {
    std::ifstream file = openAssetFile(filename);
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        auto parts = splitLine(line, '|');
        if (parts.size() >= 5) {
            int roomNumber = std::stoi(parts[0]);
            std::string theme = parts[1];
            std::vector<Enemy> enemies;
            for (std::size_t i = 2; i + 2 < parts.size(); i += 3) {
                enemies.emplace_back(
                    parts[i], std::stoi(parts[i + 1]), std::stoi(parts[i + 2]));
            }
            rooms_.emplace_back(roomNumber, theme, enemies);
        }
    }
}

void Game::offerBoon(Player& hero) const {
    if (availableBoons_.empty()) {
        return;
    }
    std::cout << "\n=== CHAMBER CLEARED! CHOOSE A BOON ===\n";
    for (std::size_t i = 0; i < availableBoons_.size(); ++i) {
        std::cout << (i + 1) << ". " << availableBoons_[i] << "\n";
    }
    std::cout << "Pick (1-" << availableBoons_.size() << "): ";

    std::size_t choice = 0;
    if (std::cin >> choice && choice >= 1 && choice <= availableBoons_.size()) {
        availableBoons_[choice - 1].applyTo(hero);
    } else {
        availableBoons_[0].applyTo(hero);
    }
}

void Game::run() {
    Player hero = initialHero_;

    for (std::size_t i = 0; i < rooms_.size(); ++i) {
        std::cout << "\nEntering -> " << rooms_[i] << "\n";
        rooms_[i].playCombat(hero);

        if (!hero.isAlive()) {
            std::cout << "\nDefeated! Sent back to the House of Hades.\n";
            return;
        }

        if (i + 1 < rooms_.size()) {
            offerBoon(hero);
        }
    }

    std::cout << "\n=== ESCAPED! ===\nFinal Stats: " << hero << "\n";
}

std::ostream& operator<<(std::ostream& os, const Game& game) {
    os << "=== JOC PROST ===\nHero: " << game.initialHero_
       << "\nBoons loaded: " << game.availableBoons_.size();
    for (const auto& room : game.rooms_) {
        os << "\n" << room;
    }
    return os;
}
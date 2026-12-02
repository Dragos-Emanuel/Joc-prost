#include "Room.h"
#include <cstddef>

Room::Room(int roomNumber, const std::string& theme, const std::vector<Enemy>& enemies)
    : roomNumber_(roomNumber), theme_(theme), enemies_(enemies) {}

bool Room::isCleared() const {
    for (const auto& enemy : enemies_) {
        if (enemy.isAlive()) {
            return false;
        }
    }
    return true;
}

void Room::playCombat(Player& hero) {
    std::cout << "\n=== CHAMBER " << roomNumber_ << ": " << theme_ << " ===\n";

    while (hero.isAlive() && !isCleared()) {
        std::cout << "\n" << hero << "\nEnemies:\n";
        std::size_t targetIndex = enemies_.size();
        for (std::size_t i = 0; i < enemies_.size(); ++i) {
            if (enemies_[i].isAlive()) {
                std::cout << "  - " << enemies_[i] << "\n";
                if (targetIndex == enemies_.size()) {
                    targetIndex = i;
                }
            }
        }

        if (targetIndex == enemies_.size()) {
            break;
        }

        Enemy& target = enemies_[targetIndex];
        std::cout << "Choose action (1 = Attack " << target.getName()
                  << ", 2 = Dash & Counter): ";
        int choice = 0;
        if (!(std::cin >> choice)) {
            break;
        }

        if (choice == 2) {
            target.takeDamage(hero.getDamage() / 2);
            std::cout << "Remi dashes and counters " << target.getName() << "!\n";
            for (const auto& enemy : enemies_) {
                if (enemy.isAlive()) {
                    hero.takeDamage(enemy.getDamage() / 2);
                }
            }
        } else {
            target.takeDamage(hero.getDamage());
            std::cout << "Remi strikes " << target.getName() << "!\n";
            for (const auto& enemy : enemies_) {
                if (enemy.isAlive()) {
                    hero.takeDamage(enemy.getDamage());
                }
            }
        }
    }
}

std::ostream& operator<<(std::ostream& os, const Room& room) {
    os << "Chamber " << room.roomNumber_ << " (" << room.theme_ << ")";
    for (const auto& enemy : room.enemies_) {
        os << "\n  - " << enemy;
    }
    return os;
}
#include <iostream>
#include "Enemy.h"
#include "Player.h"

int main() {
    Player hero("Remi", 100, 15);
    Enemy skeleton("Skeleton", 60, 12);

    std::cout << "=== CHAMBER 1 ===\n";

    while (hero.isAlive() && skeleton.isAlive()) {
        std::cout << "\n" << hero << "\n" << skeleton << "\n";
        std::cout << "Choose action (1 = Attack, 2 = Dash & Countr): ";

        int choice = 0;
        std::cin >> choice;

        if (choice == 2) {
            int reducedDamage = skeleton.getDamage() / 2;
            skeleton.takeDamage(hero.getDamage() / 2);
            hero.takeDamage(reducedDamage);
            std::cout << "Remi dashes through the swing and counters!\n";
        } else {
            skeleton.takeDamage(hero.getDamage());
            if (skeleton.isAlive()) {
                hero.takeDamage(skeleton.getDamage());
            }
            std::cout << "Remi strikes " << skeleton.getName() << "!\n";
        }
    }

    std::cout << "\n=== RESULT ===\n";
    if (hero.isAlive()) {
        std::cout << "Victory! " << hero << "\n";
    } else {
        std::cout << "Defeated! Sent back to the House of Hades.\n";
    }

    return 0;
}
#include <iostream>
#include "Boon.h"
#include "Enemy.h"
#include "Player.h"

int main() {
    Player hero("Remi", 100, 15);
    Enemy skeleton("Skeleton", 60, 12);

    std::cout << "=== CHAMBER 1 ===\n";

    while (hero.isAlive() && skeleton.isAlive()) {
        std::cout << "\n" << hero << "\n" << skeleton << "\n";
        std::cout << "Choose action (1 = Attack, 2 = Dash & Counter): ";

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

    if (!hero.isAlive()) {
        std::cout << "\nDefeated! Sent back to the House of Hades.\n";
        return 0;
    }

    std::cout << "\n=== CHAMBER CLEARED! CHOOSE A BOON ===\n";
    Boon superbetBoon("Superbet", "Free spin", 8, 0);
    Boon GTA6Boon("GTA6", "Xbox one cumva merge", 2, 35);

    std::cout << "1. " << superbetBoon << "\n";
    std::cout << "2. " << GTA6Boon << "\n";
    std::cout << "Pick (1 or 2): ";

    int boonChoice = 0;
    std::cin >> boonChoice;

    if (boonChoice == 1) {
        superbetBoon.applyTo(hero);
    } else {
        GTA6Boon.applyTo(hero);
    }

    std::cout << "\nUpgraded Hero: " << hero << "\n";
    return 0;
}
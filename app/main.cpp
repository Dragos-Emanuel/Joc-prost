#include <iostream>
#include "Game.h"

int main() {
    Game jocProst("player.txt", "boons.txt", "rooms.txt");
    std::cout << jocProst << "\n";
    jocProst.run();
    return 0;
}
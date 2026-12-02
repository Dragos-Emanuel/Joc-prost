#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "Enemy.h"
#include "Player.h"

class Room {
private:
    int roomNumber_;
    std::string theme_;
    std::vector<Enemy> enemies_;

public:
    Room(int roomNumber, const std::string& theme, const std::vector<Enemy>& enemies);

    bool isCleared() const;
    void playCombat(Player& hero);

    friend std::ostream& operator<<(std::ostream& os, const Room& room);
};
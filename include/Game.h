#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "Boon.h"
#include "Player.h"
#include "Room.h"

class Game {
private:
    Player initialHero_;
    std::vector<Boon> availableBoons_;
    std::vector<Room> rooms_;

    void loadPlayer(const std::string& filename);
    void loadBoons(const std::string& filename);
    void loadRooms(const std::string& filename);
    void offerBoon(Player& hero) const;

public:
    Game(const std::string& playerFile, const std::string& boonsFile, const std::string& roomsFile);
    void run();

    friend std::ostream& operator<<(std::ostream& os, const Game& game);
};
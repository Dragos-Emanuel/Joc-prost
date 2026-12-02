//
// Created by User on 12/2/2026.
//
#pragma once

#include <iostream>
#include <string>

class Player {
private:
    std::string name_;
    int hp_;
    int maxHp_;
    int damage_;

public:
    // Constructor: sets starting values when you create a Player
    Player(const std::string& name, int maxHp, int damage);

    // Getters: 'const' promises these won't modify the Player
    int getHp() const;
    int getDamage() const;
    bool isAlive() const;

    // Actions: these modify the Player's state
    void takeDamage(int amount);
    void heal(int amount);
    void boostDamage(int bonus);

    // Lets you print a Player directly with: std::cout << hero;
    friend std::ostream& operator<<(std::ostream& os, const Player& player);
};
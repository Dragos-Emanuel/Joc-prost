#pragma once

#include <iostream>
#include <string>

class Player {
private:
    std::string name_;
    int hp_;
    int maxHp_;
    int damage_;
    static int activeInstances_;

public:
    Player(const std::string& name, int maxHp, int damage);
    Player(const Player& other);
    Player& operator=(const Player& other);
    ~Player();

    int getDamage() const;
    bool isAlive() const;

    void takeDamage(int amount);
    void heal(int amount);
    void boostDamage(int bonus);

    friend std::ostream& operator<<(std::ostream& os, const Player& player);
};
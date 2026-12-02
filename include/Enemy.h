#pragma once

#include <iostream>
#include <string>

class Enemy {
private:
    std::string name_;
    int hp_;
    int maxHp_;
    int damage_;

public:
    Enemy(const std::string& name, int maxHp, int damage);

    const std::string& getName() const;
    int getHp() const;
    int getDamage() const;
    bool isAlive() const;

    void takeDamage(int amount);

    friend std::ostream& operator<<(std::ostream& os, const Enemy& enemy);
};
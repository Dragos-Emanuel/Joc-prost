#pragma once

#include <iostream>
#include <string>
#include "Player.h"

class Boon {
private:
    std::string god_;
    std::string name_;
    int damageBonus_;
    int healAmount_;

public:
    Boon(const std::string& god, const std::string& name, int damageBonus, int healAmount);

    void applyTo(Player& player) const;

    friend std::ostream& operator<<(std::ostream& os, const Boon& boon);
};
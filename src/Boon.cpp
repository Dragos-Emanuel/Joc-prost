#include "Boon.h"

Boon::Boon(const std::string& god, const std::string& name, int damageBonus, int healAmount)
    : god_(god), name_(name), damageBonus_(damageBonus), healAmount_(healAmount) {}

void Boon::applyTo(Player& player) const {
    if (damageBonus_ > 0) {
        player.boostDamage(damageBonus_);
    }
    if (healAmount_ > 0) {
        player.heal(healAmount_);
    }
}

std::ostream& operator<<(std::ostream& os, const Boon& boon) {
    os << "[" << boon.god_ << "] " << boon.name_
       << " (+" << boon.damageBonus_ << " DMG, +" << boon.healAmount_ << " HP)";
    return os;
}
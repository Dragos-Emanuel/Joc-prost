#include "Player.h"

Player::Player(const std::string& name, int maxHp, int damage)
    : name_(name), hp_(maxHp), maxHp_(maxHp), damage_(damage) {}

int Player::getHp() const {
    return hp_;
}

int Player::getDamage() const {
    return damage_;
}

bool Player::isAlive() const {
    return hp_ > 0;
}

void Player::takeDamage(int amount) {
    hp_ -= amount;
    if (hp_ < 0) {
        hp_ = 0;
    }
}

void Player::heal(int amount) {
    hp_ += amount;
    if (hp_ > maxHp_) {
        hp_ = maxHp_;
    }
}

void Player::boostDamage(int bonus) {
    damage_ += bonus;
}

std::ostream& operator<<(std::ostream& os, const Player& player) {
    os << player.name_ << " [HP: " << player.hp_ << "/" << player.maxHp_
       << " | DMG: " << player.damage_ << "]";
    return os;
}
#include "Player.h"

int Player::activeInstances_ = 0;

Player::Player(const std::string& name, int maxHp, int damage)
    : name_(name), hp_(maxHp), maxHp_(maxHp), damage_(damage) {
    ++activeInstances_;
}

Player::Player(const Player& other)
    : name_(other.name_), hp_(other.hp_), maxHp_(other.maxHp_), damage_(other.damage_) {
    ++activeInstances_;
}

Player& Player::operator=(const Player& other) {
    if (this == &other) {
        return *this;
    }
    name_ = other.name_;
    hp_ = other.hp_;
    maxHp_ = other.maxHp_;
    damage_ = other.damage_;
    return *this;
}

Player::~Player() {
    --activeInstances_;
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
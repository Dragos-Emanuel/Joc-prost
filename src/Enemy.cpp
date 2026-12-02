#include "Enemy.h"

Enemy::Enemy(const std::string& name, int maxHp, int damage)
    : name_(name), hp_(maxHp), maxHp_(maxHp), damage_(damage) {}

const std::string& Enemy::getName() const {
    return name_;
}

int Enemy::getHp() const {
    return hp_;
}

int Enemy::getDamage() const {
    return damage_;
}

bool Enemy::isAlive() const {
    return hp_ > 0;
}

void Enemy::takeDamage(int amount) {
    hp_ -= amount;
    if (hp_ < 0) {
        hp_ = 0;
    }
}

std::ostream& operator<<(std::ostream& os, const Enemy& enemy) {
    os << enemy.name_ << " [HP: " << enemy.hp_ << "/" << enemy.maxHp_
       << " | DMG: " << enemy.damage_ << "]";
    return os;
}

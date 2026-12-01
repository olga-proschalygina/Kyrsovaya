#include "player.hpp"
#include "game_exceptions.hpp"
#include <iostream>

namespace game {
    Player::Player(const std::string& name, int health, int potions, const std::string& weaponName, int weaponDamage)
        : BaseEntity(name, health), m_weapon(weaponName, weaponDamage), m_potions(potions), m_strategy(std::make_unique<NormalDamageStrategy>()) {
        if (m_potions < 0) throw GameRuleException("Зелий < 0");
    }
    Player::Player(const Player& other)
        : BaseEntity(other), m_weapon(other.m_weapon), m_potions(other.m_potions), m_strategy(std::make_unique<NormalDamageStrategy>()) {}
    Player::~Player() {}

    void Player::ReceiveDamage(int damage) { BaseEntity::ReceiveDamage(damage); }
    std::unique_ptr<BaseEntity> Player::Clone() const { return std::make_unique<Player>(*this); }
    std::string Player::Describe() const { return BaseEntity::Describe() + ", зелий: " + std::to_string(m_potions); }

    void Player::UsePotion() {
        if (m_potions <= 0) throw GameRuleException("Нет зелий!");
        m_potions--;
        m_health = (m_health + 30 > m_maxHealth) ? m_maxHealth : m_health + 30;
    }

    int Player::Attack() {
        int dmg = m_strategy->CalculateDamage(m_weapon.Attack());
        return dmg;
    }
    void Player::SetStrategy(std::unique_ptr<ICombatStrategy> strategy) { m_strategy = std::move(strategy); }
}
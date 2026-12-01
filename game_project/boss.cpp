#include "boss.hpp"
#include "game_exceptions.hpp"

namespace game {
    Boss::Boss(const std::string& name, int health, int damage)
        : BaseEntity(name, health), m_damage(damage > 0 ? damage : 1) {
        if (damage <= 0) throw GameRuleException("Урон <= 0");
    }
    Boss::Boss(const Boss& other) : BaseEntity(other), m_damage(other.m_damage) {}
    Boss::~Boss() {}

    void Boss::ReceiveDamage(int damage) { BaseEntity::ReceiveDamage(damage); }
    std::unique_ptr<BaseEntity> Boss::Clone() const { return std::make_unique<Boss>(*this); }
    std::string Boss::Describe() const { return "БОСС: " + m_name + " (Урон: " + std::to_string(m_damage) + ")"; }
}
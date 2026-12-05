#include "boss.hpp"
#include <iostream>

namespace game {
    Boss::Boss(const std::string& name, int health, int damage)
        : BaseEntity(name, health), m_damage(damage > 0 ? damage : 1) {}

    Boss::Boss(const Boss& other) : BaseEntity(other), m_damage(other.m_damage) {}

    Boss::~Boss() {}

    void Boss::ReceiveDamage(int damage) {
        if (damage <= 0) return;
        m_health = (m_health - damage < 0) ? 0 : m_health - damage;
        std::cout << "[Boss] " << m_name << " получил урон " << damage << ". ОЗ: " << m_health << "\n";
    }

    std::unique_ptr<BaseEntity> Boss::Clone() const {
        return std::make_unique<Boss>(*this);
    }

    std::string Boss::Describe() const {
        return "БОСС: " + m_name + " (Урон: " + std::to_string(m_damage) + ")";
    }
}
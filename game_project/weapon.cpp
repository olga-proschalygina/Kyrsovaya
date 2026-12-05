#include "weapon.hpp"

namespace game {
    Weapon::Weapon(const std::string& name, int damage)
        : m_name(name), m_damage(damage > 0 ? damage : 1) {}

    int Weapon::Attack() const { return m_damage; }
}
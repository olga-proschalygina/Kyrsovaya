#pragma once
#include <string>

namespace game {
    class Weapon {
    private:
        std::string m_name;
        int m_damage;
    public:
        Weapon(const std::string& name, int damage);
        int Attack() const;
        std::string GetName() const { return m_name; }
    };
}
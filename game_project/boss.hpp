#pragma once
#include "entity.hpp"

namespace game {
    class Boss : public BaseEntity {
    private:
        int m_damage;
    public:
        Boss(const std::string& name, int health, int damage);
        Boss(const Boss& other);
        ~Boss() override;

        void ReceiveDamage(int damage) override;
        std::unique_ptr<BaseEntity> Clone() const override;
        std::string Describe() const override;
        std::string GetTypeName() const override { return "Босс"; }
        std::string GetAttackMessage() const override { return "Босс атакует!"; }

        int GetDamage() const { return m_damage; }
    };
}
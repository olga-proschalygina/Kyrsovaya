#pragma once
#include <memory>

namespace game {
    class ICombatStrategy {
    public:
        virtual ~ICombatStrategy() = default;
        virtual int CalculateDamage(int baseDamage) const = 0;
    };

    class NormalDamageStrategy : public ICombatStrategy {
    public:
        int CalculateDamage(int baseDamage) const override { return baseDamage; }
    };

    class CriticalDamageStrategy : public ICombatStrategy {
    public:
        int CalculateDamage(int baseDamage) const override { return baseDamage * 2; }
    };
}
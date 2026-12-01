#pragma once
#include <string>

namespace game {
    class IAttackable {
    public:
        virtual ~IAttackable() = default;
        virtual void ReceiveDamage(int damage) = 0;
        virtual std::string GetAttackMessage() const = 0;
    };
}
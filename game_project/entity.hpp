#pragma once
#include <string>
#include <memory>
#include <iostream>

namespace game {

    class BaseEntity {
    protected:
        std::string m_name;
        int m_health;
        int m_maxHealth;
        inline static int s_nextId{ 1 };
        int m_id;

    public:
        BaseEntity(const std::string& name, int health);
        BaseEntity(const BaseEntity& other);
        virtual ~BaseEntity();

        virtual void ReceiveDamage(int damage) = 0; // Чисто виртуальный
        virtual std::unique_ptr<BaseEntity> Clone() const = 0;
        virtual std::string Describe() const;

        int GetId() const { return m_id; }
        std::string GetName() const { return m_name; }
        int GetHealth() const { return m_health; }
        bool IsAlive() const { return m_health > 0; }
    };

    // Дружественная функция вывода для иерархии (перегрузка «)
    std::ostream& operator<<(std::ostream& out, const BaseEntity& item);

}
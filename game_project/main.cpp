#include "game_world.hpp"
#include "rubles.hpp"
#include "templates.hpp"
#include "game_exceptions.hpp"
#include <iostream>
#include <vector>
#include <map>
#include <list>
#include <variant>
#include <algorithm>
#include <ranges>
#include <functional>
#include <windows.h>

using namespace game;

// 1. Variant для типов урона
struct PhysicalDamage { int amount; };
struct MagicDamage { int amount; std::string element; };
struct PoisonDamage { int amount; int duration; };
using DamageType = std::variant<PhysicalDamage, MagicDamage, PoisonDamage>;

// 2. Класс с std::function в поле (ЛР7 п.6)
class DamageCalculator {
private:
    std::function<int(int)> m_modifier;
public:
    DamageCalculator(std::function<int(int)> modifier) : m_modifier(modifier) {}
    void SetModifier(std::function<int(int)> modifier) { m_modifier = modifier; }
    int Calculate(int baseDamage) const { return m_modifier(baseDamage); }
};

int main() {
    SetConsoleOutputCP(65001);
    try {
        // --- 1. Контейнеры: std::vector и std::map ---
        std::vector < std::unique_ptr < BaseEntity>> entities;
        entities.push_back(std::make_unique<Player>("Hero", 100, 2, "Sword", 20));
        entities.push_back(std::make_unique<Boss>("Dragon", 200, 45));
        entities.push_back(std::make_unique<Boss>("Goblin", 50, 10));

        std::map<std::string, int> monsterKills;
        monsterKills["Dragon"] = 1;
        monsterKills["Goblin"] = 5;

        // --- 2. Алгоритмы: сортировка и поиск ---
        std::cout << "=== Сортировка по имени ===\n";
        std::ranges::sort(entities, [](const auto& a, const auto& b) {
            return a->GetName() < b->GetName();
            });
        for (const auto& e : entities) std::cout <<* e << "\n";

        std::cout << "\n=== Поиск с find_if ===\n";
        auto it = std::ranges::find_if(entities, [](const auto& e) {
            return e->GetName() == "Dragon";
            });
        if (it != entities.end()) {
            std::cout << "Найден: " << * *it << "\n";
        }

        // --- 3. Views: фильтрация живых врагов (ленивые вычисления) ---
        std::cout << "\n=== Views: только живые ===\n";
        auto aliveView = entities | std::views::filter([](const auto& e) {
            return e->IsAlive();
            });
        for (const auto& e : aliveView) {
            std::cout << e->GetName() << " (ОЗ: " << e->GetHealth() << ")\n";
        }

        // --- 4. Variant и visit ---
        std::cout << "\n=== Variant (Типы урона) ===\n";
        std::vector<DamageType> attacks{
            PhysicalDamage{20},
            MagicDamage{30, "Fire"},
            PoisonDamage{5, 3}
        };

        for (const auto& attack : attacks) {
            std::visit([](const auto& dmg) {
                using T = std::decay_t<decltype(dmg)>;
                if constexpr (std::is_same_v<T, PhysicalDamage>) {
                    std::cout << "Физ. урон: " << dmg.amount << "\n";
                }
                else if constexpr (std::is_same_v<T, MagicDamage>) {
                    std::cout << "Маг. урон (" << dmg.element << "): " << dmg.amount << "\n";
                }
                else if constexpr (std::is_same_v<T, PoisonDamage>) {
                    std::cout << "Яд: " << dmg.amount << " в течение " << dmg.duration << " ходов\n";
                }
                }, attack);
        }

        // --- 5. Захват переменных лямбдами ---
        std::cout << "\n=== Захват переменных ===\n";
        int limit = 50;
        auto byValue = [limit](const auto& e) { return e->GetHealth() > limit; };
        auto byReference = [&limit](const auto& e) { return e->GetHealth() > limit; };

        limit = 100; // Меняем переменную

        std::cout << "Захват по значению (limit=50): " << std::ranges::count_if(entities, byValue) << "\n";
        std::cout << "Захват по ссылке (limit=100): " << std::ranges::count_if(entities, byReference) << "\n";

        // --- 6. std::function в поле ---
        std::cout << "\n=== std::function в поле ===\n";
        DamageCalculator calc([](int base) { return base; }); // Обычный урон
        std::cout << "Обычный урон (20): " << calc.Calculate(20) << "\n";

        calc.SetModifier([](int base) { return base * 2; }); // Критический урон
        std::cout << "Критический урон (20): " << calc.Calculate(20) << "\n";

        // --- 7. Обобщенная лямбда (auto) ---
        std::cout << "\n=== Обобщенная лямбда ===\n";
        auto printContainer = [](const auto& container) {
            for (const auto& item : container) {
                // Если это unique_ptr, выводим через разыменование
                if constexpr (requires { *item; }) std::cout <<**& item << "; ";
                else std::cout << item << "; ";
            }
            std::cout << "\n";
            };

        std::list<std::string> names{ "Hero", "Dragon" };
        std::vector<Rubles> money{ Rubles(10), Rubles(50) };

        printContainer(names);
        printContainer(money);

    }
    catch (const std::exception& ex) {
        std::cerr << "Ошибка: " << ex.what() << "\n";
    }
    return 0;
}
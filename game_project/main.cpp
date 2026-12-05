#include <iostream>
#include <vector>
#include <memory>
#include <windows.h>

#include "game_world.hpp"
#include "player.hpp"
#include "boss.hpp"
#include "rubles.hpp"
#include "templates.hpp"

using namespace game;

// 1. Демонстрация перегрузки функций (ЛР 6)
void PrintInfo(const Player& p) {
    std::cout << "Перегрузка (Player): " << p.GetName() << "\n";
}

void PrintInfo(int id) {
    std::cout << "Перегрузка (int): ID = " << id << "\n";
}

int main() {
    SetConsoleOutputCP(65001); // Для вывода русского текста в консоль

    try {
        std::cout << "=== 1. Перегрузка функций ===\n";
        auto hero = std::make_unique<Player>("Hero", 100, 1, "Excalibur", 20);
        PrintInfo(*hero);
        PrintInfo(42);

        std::cout << "\n=== 2. Перегрузка операторов и friend (Rubles) ===\n";
        Rubles fine(10);
        Rubles deposit(250, 50);

        // Используем перегруженные операторы * и +
        Rubles total = fine * 12 + deposit;
        std::cout << "Итоговая сумма: " << total << "\n";
        std::cout << std::boolalpha << "Штраф меньше залога? " <<(fine < deposit) << "\n";

        std::cout << "\n=== 3. Дружественный вывод для иерархии (operator«) ===\n";
        auto boss = std::make_unique<Boss>("Dragon", 200, 45);
        std::cout <<* hero << "\n";
        std::cout <<* boss << "\n";

        std::cout << "\n=== 4. Шаблонная функция с концептом (Percent) ===\n";
        std::cout << "Процент (int): " << Percent(3, 12) << "%\n";
        std::cout << "Процент (double): " << Percent(1.5, 6.0) << "%\n";

        std::cout << "\n=== 5. Шаблонный класс (Catalog) ===\n";
        Catalog<Player> players("Герои");
        players.Add(std::make_unique<Player>(*hero));
        std::cout << "Игроков в каталоге: " << players.Size() << "\n";

        std::cout << "\n=== 6. Бой через GameWorld ===\n";
        auto battleHero = std::make_shared<Player>(*hero);

        // Передаем игрока и босса в GameWorld. 
        GameWorld world(battleHero, std::move(boss));
        world.StartCombat();

    }
    catch (const std::exception& ex) {
        std::cerr << "\n[ОШИБКА]: " << ex.what() << "\n";
    }

    std::cout << "\n=== Конец программы ===\n";
    return 0;
}
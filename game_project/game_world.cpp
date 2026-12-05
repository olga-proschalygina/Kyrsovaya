#include "game_world.hpp"
#include <iostream>

namespace game {
    GameWorld::GameWorld(std::shared_ptr<Player> player, std::unique_ptr<Boss> boss)
        : m_player(player), m_boss(std::move(boss)) {}

    void GameWorld::StartCombat() {
        if (!m_player || !m_boss) return;
        if (!m_player->IsAlive()) {
            std::cout << "Игрок мертв.\n";
            return;
        }

        std::cout << "[Boss] " << m_boss->GetName() << " атакует " << m_player->GetName() << "!\n";
        m_player->ReceiveDamage(m_boss->GetDamage());

        if (!m_boss->IsAlive()) {
            std::cout << "Босс побежден!\n";
            return;
        }
        m_boss->ReceiveDamage(m_player->Attack());
    }
}
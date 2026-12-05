#pragma once
#include "entity.hpp"
#include <concepts>
#include <vector>
#include <memory>
#include <utility>
#include <stdexcept>
#include <iostream>

namespace game {

    // 1. Концепт: принимает только числа (целые или с плавающей точкой)
    template <typename T>
    concept Numeric = std::integral<T> || std::floating_point<T>;

    // 2. Шаблонная функция с использованием концепта
    template <Numeric T>
    double Percent(T part, T whole) {
        if (whole == 0) throw std::invalid_argument("Деление на ноль");
        return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
    }

    // 3. Шаблонный класс с концептом std::derived_from
    template <typename T>
        requires std::derived_from<T, BaseEntity>
    class Catalog {
    private:
        std::string m_name;
        std::vector < std::unique_ptr < T>> m_items;

    public:
        explicit Catalog(std::string_view name) : m_name(name) {}

        void Add(std::unique_ptr<T> item) {
            m_items.push_back(std::move(item));
        }

        std::size_t Size() const {
            return m_items.size();
        }

        T& operator[](std::size_t index) {
            return *m_items.at(index);
        }

        // 4. Шаблонный метод (свой параметр U)
        template <typename U>
            requires std::derived_from<U, T>
        void TakeAll(Catalog<U>& other) {
            for (auto& item : other.ReleaseAll()) {
                m_items.push_back(std::move(item));
            }
        }

        std::vector < std::unique_ptr < T>> ReleaseAll() {
            return std::exchange(m_items, {});
        }
    };

} // namespace game
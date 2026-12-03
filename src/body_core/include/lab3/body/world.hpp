#pragma once

#include "body.hpp"
#include <memory>
#include <vector>

namespace lab3::body
{

// Агрегированная статистика по всем телам
struct WorldStats
{
    int count;
    double totalMass;
    double totalVolume;
    double avgMass;
    double avgDensity;
    double minMass;
    double maxMass;
    double minVolume;
    double maxVolume;
};

// Вывод статистики — форматирование прямо здесь, не в main
std::ostream& operator<<(std::ostream& os, const WorldStats& s);

class World
{
  public:
    // Добавить тело в мир (передача владения через unique_ptr)
    void addBody(std::unique_ptr<RigidBody> body);

    // Получить все тела (только для чтения)
    const std::vector<std::unique_ptr<RigidBody>>& bodies() const;

    // Количество тел
    int count() const;

    // Агрегированные характеристики
    double totalMass() const;
    double totalVolume() const;
    double avgMass() const;
    double avgDensity() const;
    double minMass() const;
    double maxMass() const;
    double minVolume() const;
    double maxVolume() const;

    // Собрать всю статистику сразу
    WorldStats stats() const;

  private:
    std::vector<std::unique_ptr<RigidBody>> m_bodies;
};

} // namespace lab3::body

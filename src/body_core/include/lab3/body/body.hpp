#pragma once
#include <string>

namespace lab3::body
{
// объявняем класс твердых тел
class RigidBody
{
  public:
    explicit RigidBody(double density) : m_density(density) {}

    // Виртуальный деструктор
    virtual ~RigidBody() = default;

    // Виртуальные методы (реализованы по-своему в каждом классе)
    virtual double volume() const = 0;

    // Возвращает строковое описание тела (для команды list)
    virtual std::string describe() const = 0;

    double density() const
    {
        return m_density;
    }
    double mass() const
    {
        return m_density * volume();
    }

  private:
    double m_density;
};
} // namespace lab3::body

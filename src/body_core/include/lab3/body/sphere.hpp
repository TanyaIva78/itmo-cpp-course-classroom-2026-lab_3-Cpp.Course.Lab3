#pragma once

#include "body.hpp"

namespace lab3::body
{

class Sphere : public RigidBody
{
  public:
    Sphere(double radius, double density);

    double volume() const override;
    std::string describe() const override;

    double radius() const;

  private:
    double m_radius;
};

} // namespace lab3::body

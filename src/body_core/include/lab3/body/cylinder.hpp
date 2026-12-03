#pragma once

#include "body.hpp"

namespace lab3::body
{

class Cylinder : public RigidBody
{
  public:
    Cylinder(double radius, double height, double density);

    double volume() const override;
    std::string describe() const override;

    double radius() const;
    double height() const;

  private:
    double m_radius;
    double m_height;
};

} // namespace lab3::body

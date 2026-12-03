#pragma once

#include "body.hpp"

namespace lab3::body
{

class Box : public RigidBody
{
  public:
    Box(double width, double height, double depth, double density);

    double volume() const override;
    std::string describe() const override;

    double width() const;
    double height() const;
    double depth() const;

  private:
    double m_width;
    double m_height;
    double m_depth;
};

} // namespace lab3::body

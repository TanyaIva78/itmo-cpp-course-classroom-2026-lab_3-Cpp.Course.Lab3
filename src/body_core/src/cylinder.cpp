#include "lab3/body/cylinder.hpp"
#include <iomanip>
#include <numbers>
#include <sstream>

namespace lab3::body
{

Cylinder::Cylinder(double radius, double height, double density)
    : RigidBody(density), m_radius(radius), m_height(height)
{
}

double Cylinder::volume() const
{
    // V = pi * r^2 * h
    return std::numbers::pi * m_radius * m_radius * m_height;
}

double Cylinder::radius() const
{
    return m_radius;
}
double Cylinder::height() const
{
    return m_height;
}

std::string Cylinder::describe() const
{
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(3);
    oss << "Cylinder: r=" << m_radius << ", h=" << m_height << ", density=" << density() << ", volume=" << volume()
        << ", mass=" << mass();
    return oss.str();
}

} // namespace lab3::body


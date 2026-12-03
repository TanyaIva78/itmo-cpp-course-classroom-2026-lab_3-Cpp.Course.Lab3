#include "lab3/body/sphere.hpp"
#include <iomanip>
#include <numbers>
#include <sstream>

namespace lab3::body
{

Sphere::Sphere(double radius, double density) : RigidBody(density), m_radius(radius) {}

double Sphere::volume() const
{
    // V = (4/3) * pi * r^3
    return (4.0 / 3.0) * std::numbers::pi * m_radius * m_radius * m_radius;
}

double Sphere::radius() const
{
    return m_radius;
}

std::string Sphere::describe() const
{
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(3);
    oss << "Sphere: r=" << m_radius << ", density=" << density() << ", volume=" << volume() << ", mass=" << mass();
    return oss.str();
}

} // namespace lab3::body

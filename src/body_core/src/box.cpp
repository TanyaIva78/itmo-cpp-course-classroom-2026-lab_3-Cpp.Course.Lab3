#include "lab3/body/box.hpp"
#include <iomanip>
#include <sstream>

namespace lab3::body
{

Box::Box(double width, double height, double depth, double density)
    : RigidBody(density), m_width(width), m_height(height), m_depth(depth)
{
}

double Box::volume() const
{
    // V = w * h * d
    return m_width * m_height * m_depth;
}

double Box::width() const
{
    return m_width;
}
double Box::height() const
{
    return m_height;
}
double Box::depth() const
{
    return m_depth;
}

std::string Box::describe() const
{
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(3);
    oss << "Parallelepiped: " << m_width << "x" << m_height << "x" << m_depth << ", density=" << density()
        << ", volume=" << volume() << ", mass=" << mass();
    return oss.str();
}

} // namespace lab3::body

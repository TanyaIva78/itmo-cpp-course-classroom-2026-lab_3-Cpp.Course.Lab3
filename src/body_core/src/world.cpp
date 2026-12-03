#include "lab3/body/world.hpp"
#include <algorithm>
#include <iomanip>
#include <limits>
#include <ostream>

namespace lab3::body
{

void World::addBody(std::unique_ptr<RigidBody> body)
{
    m_bodies.push_back(std::move(body));
}

const std::vector<std::unique_ptr<RigidBody>>& World::bodies() const
{
    return m_bodies;
}

int World::count() const
{
    return static_cast<int>(m_bodies.size());
}

double World::totalMass() const
{
    double sum = 0.0;
    for (const auto& body : m_bodies)
    {
        sum += body->mass();
    }
    return sum;
}

double World::totalVolume() const
{
    double sum = 0.0;
    for (const auto& body : m_bodies)
    {
        sum += body->volume();
    }
    return sum;
}

double World::avgMass() const
{
    if (m_bodies.empty())
        return 0.0;
    return totalMass() / count();
}

double World::avgDensity() const
{
    double vol = totalVolume();
    if (vol == 0.0)
        return 0.0;
    return totalMass() / vol;
}

double World::minMass() const
{
    if (m_bodies.empty())
        return 0.0;
    double minVal = std::numeric_limits<double>::max();
    for (const auto& body : m_bodies)
    {
        if (body->mass() < minVal)
            minVal = body->mass();
    }
    return minVal;
}

double World::maxMass() const
{
    if (m_bodies.empty())
        return 0.0;
    double maxVal = std::numeric_limits<double>::lowest();
    for (const auto& body : m_bodies)
    {
        if (body->mass() > maxVal)
            maxVal = body->mass();
    }
    return maxVal;
}

double World::minVolume() const
{
    if (m_bodies.empty())
        return 0.0;
    double minVal = std::numeric_limits<double>::max();
    for (const auto& body : m_bodies)
    {
        if (body->volume() < minVal)
            minVal = body->volume();
    }
    return minVal;
}

double World::maxVolume() const
{
    if (m_bodies.empty())
        return 0.0;
    double maxVal = std::numeric_limits<double>::lowest();
    for (const auto& body : m_bodies)
    {
        if (body->volume() > maxVal)
            maxVal = body->volume();
    }
    return maxVal;
}

WorldStats World::stats() const
{
    WorldStats s;
    s.count = count();
    s.totalMass = totalMass();
    s.totalVolume = totalVolume();
    s.avgMass = avgMass();
    s.avgDensity = avgDensity();
    s.minMass = minMass();
    s.maxMass = maxMass();
    s.minVolume = minVolume();
    s.maxVolume = maxVolume();
    return s;
}

std::ostream& operator<<(std::ostream& os, const WorldStats& s)
{
    os << std::fixed << std::setprecision(4);
    os << "Bodies:          " << s.count << "\n"
       << "Total mass:      " << s.totalMass << "\n"
       << "Total volume:    " << s.totalVolume << "\n"
       << "Average mass:    " << s.avgMass << "\n"
       << "Average density: " << s.avgDensity << "\n"
       << "Min mass:        " << s.minMass << "\n"
       << "Max mass:        " << s.maxMass << "\n"
       << "Min volume:      " << s.minVolume << "\n"
       << "Max volume:      " << s.maxVolume << "\n";
    return os;
}
} // namespace lab3::body

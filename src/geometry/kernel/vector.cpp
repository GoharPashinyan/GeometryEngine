#include "geometry/kernel/vector.h"
#include <cmath>

Vector3D::Vector3D(double x, double y, double z):m_x(x), m_y(y), m_z(z){}

double Vector3D::getX() const
{
    return m_x;
}
double Vector3D::getY() const
{
    return m_y;
}
double Vector3D::getZ() const
{
    return m_z;
}
void Vector3D::setX(double x)
{
    m_x = x;
}
void Vector3D::setY(double y)
{
    m_y = y;
}
void Vector3D::setZ(double z)
{
    m_z = z;
}

double Vector3D::dot(const Vector3D& other) const
{
    return m_x * other.m_x + m_y * other.m_y + m_z * other.m_z;
}

Vector3D Vector3D::cross(const Vector3D& other) const
{
    double x = m_y * other.m_z - m_z * other.m_y;
    double y = m_z * other.m_x - m_x * other.m_z;
    double z = m_x * other.m_y - m_y * other.m_x;

    return Vector3D(x, y, z);
}
Vector3D& Vector3D:: operator=(const Vector3D& other)
{
    m_x = other.m_x;
    m_y = other.m_y;
    m_z = other.m_z;

    return *this;
}
bool Vector3D::operator==(const Vector3D& other) const
{
    return (std::abs(m_x - other.m_x) < eps) && (std::abs(m_y - other.m_y) < eps) && (std::abs(m_z - other.m_z) < eps);
}
// Vector3D::Vector3D& operator+=(const Vector3D& other)
// {
//     m_x += other.m_x;
//     m_y += other.m_y;
//     m_z += other.m_z;
//     return *this
// }
// Vector3D::Vector3D& operator-=(const Vector3D& other)
// {
//     m_x += other.m_x;
//     m_y += other.m_y;
//     m_z += other.m_z;
//     return *this;
// }
// Vector3D::Vector3D& operator*=(const Vector3D& other)
// {
//     m_x *= other.m_x;
//     m_y *= other.m_y;
//     m_z *= other.m_z;
//     return *this;
// }
// Vector3D::Vector3D& operator/=(const Vector3D& other)
// {
//     m_x /= other.m_x;
//     m_y /= other.m_y;
//     m_z /= other.m_z;
//     return *this;
// }
// Vector3D::Vector3D operator+(const Vector3D& other) const
// {
//     return *this + other;
// }
// Vector3D::Vector3D operator-(const Vector3D& other) const
// {
//     return *this - other;
// }
// Vector3D::Vector3D operator*(const Vector3D& other) const
// {
//     return *this * other;
// }
// double Vector3D::length()
// {
//     return std::sqrt(m_x*m_x + m_y*m_y + m_z*m_z);
// }
#include "geometry/kernel/plane.h"
#include "geometry/kernel/point.h"
#include "exception/geometry_exception.h"

Plane3D::Plane3D(const Point& position, const Point& xDirection, const Point& yDirection, const Point& zDirection, const double& length)
        : m_position(position), m_xDirection(xDirection), 
        m_yDirection(yDirection), m_zDirection(zDirection), m_length(length) 
        {
            if(length < 10 || length > 2000)
            {
                throw GeometryException(ErrorType::LengthisOutside,"Length is outside the specified length range.");
            }
        }

Point Plane3D::getPosition() const
{
    return m_position;
}
double Plane3D::getLength() const
{
    return m_length;
}
Point Plane3D::getXDirection() const
{
    return m_xDirection;
}
Point Plane3D::getYDirection() const
{
    return m_yDirection;
}
Point Plane3D::getZDirection() const
{
    return m_zDirection;
}
Parser::PlaneData Plane3D::getData() const
{
    return {0, m_position, m_xDirection, m_yDirection, m_zDirection, m_length};
}

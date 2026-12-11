
int PointEngine::create(const int PlaneId, const double& x, const double& y, const double& z)
{
     if(m_safeObject.getPlane(planeId) == nullptr)
    {
        throw std::invalid_argument("Plane with the given ID does not exist.");
    }
    else if(!isPointOnPlane(planeId, p1))
    {
        throw std::invalid_argument("The line is not on the specified plane.");
    }
    auto point = std::make_unique<Point>(p1);

    return m_safeObject.addPoint(std::move(point), planeId);
}

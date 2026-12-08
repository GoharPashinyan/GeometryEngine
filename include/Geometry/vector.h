#pragma once

const double eps = 1e-9;
class Vector3D
{
    double m_x;
    double m_y;
    double m_z;

    public:
    Vector3D() = delete;
    Vector3D(double x, double y, double z);

    double getX() const;
    double getY() const;
    double getZ() const;

    void setX(double x);
    void setY(double y);
    void setZ(double z);



    Vector3D cross(const Vector3D&) const;
    double dot(const Vector3D&) const;
    //double length();

    //Vector3D& operator+=(const Vector3D&);
    //Vector3D& operator-=(const Vector3D&);
    //Vector3D& operator*=(const Vector3D&);
    //Vector3D& operator/=(const Vector3D&);
    Vector3D& operator=(const Vector3D&);
    bool operator==(const Vector3D& other) const;
    //Vector3D operator+(const Vector3D&) const;
    //Vector3D operator-(const Vector3D&) const;
    //Vector3D operator*(const Vector3D&) const;
    ~Vector3D(){};
};
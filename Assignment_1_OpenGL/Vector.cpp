#ifndef VECTOR_H
#define VECTOR_H

#include <cmath>
#define M_PI 3.14159265358979323846

struct Vector
{
public:
    float x, y, z;
    Vector(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}
    Vector &operator=(const Vector &v)
    {
        if (this == &v)
            return *this;
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    Vector operator+(const Vector &v) const { return Vector(x + v.x, y + v.y, z + v.z); }
    Vector operator-(const Vector &v) const { return Vector(x - v.x, y - v.y, z - v.z); }
    Vector operator*(const float &d) const { return Vector(x * d, y * d, z * d); }
    friend Vector operator*(const float &d, const Vector &v) { return Vector(v.x * d, v.y * d, v.z * d); }
    
    void normalize()
    {
        float len = std::sqrt(x * x + y * y + z * z);
        if (len > 1e-6f)
        {
            x /= len;
            y /= len;
            z /= len;
        }
    }

    float dot(const Vector &v) const { 
        return x * v.x + y * v.y + z * v.z;
     }

    Vector cross(const Vector& v) const {
        return Vector(
            y * v.z - z * v.y,
            z * v.x - x * v.z,
            x * v.y - y * v.x
        );
    }

    Vector rotate(const Vector& axis, float angleDeg) const {
        Vector k = axis;
        k.normalize();
        float angleRad = angleDeg * (M_PI / 180.0f); 
        float cosA = std::cos(angleRad);
        float sinA = std::sin(angleRad);
        //Rodrigues’ formula: v_rot = v*cosA + (k × v)*sinA + k*(k·v)*(1 - cosA)
        Vector term1 = (*this) * cosA;
        Vector term2 = k.cross(*this) * sinA;
        Vector term3 = k * (k.dot(*this) * (1.0f - cosA));
        return term1 + term2 + term3;
    }

    float length() const { return std::sqrt(x * x + y * y + z * z); }
    
   
};

#endif
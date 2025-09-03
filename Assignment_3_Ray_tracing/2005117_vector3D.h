#ifndef VECTOR3D_H
#define VECTOR3D_H

struct Vector3D {
    double x ,y ,z;
    Vector3D(){}
    Vector3D(double x, double y, double z){
        this->x = x;
        this->y = y;
        this->z = z;
    }

    // operators overloading
     Vector3D& operator=(const Vector3D& v) {
        if (this == &v)
            return *this;
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    Vector3D operator+(const Vector3D& v) const { return Vector3D(x + v.x, y + v.y, z + v.z); }
    Vector3D operator-(const Vector3D& v) const { return Vector3D(x - v.x, y - v.y, z - v.z); }
    Vector3D operator*(const double& d) const { return Vector3D(x * d, y * d, z * d); }
    friend Vector3D operator*(const double& d, const Vector3D& v) { return Vector3D(v.x * d, v.y * d, v.z * d); }

    void normalize() {
        double len = std::sqrt(x * x + y * y + z * z);
        if (len > 1e-9)
        {
            x /= len;
            y /= len;
            z /= len;
        }
    }

    double dot(const Vector3D& v) const {
        return x * v.x + y * v.y + z * v.z;
    }

    Vector3D cross(const Vector3D& v) const {
        return Vector3D(
            y * v.z - z * v.y,
            z * v.x - x * v.z,
            x * v.y - y * v.x
        );
    }

    Vector3D rotate(const Vector3D& axis, double angleDeg) const {
        Vector3D k = axis;
        k.normalize();
        double angleRad = angleDeg * (M_PI / 180.0);
        double cosA = std::cos(angleRad);
        double sinA = std::sin(angleRad);
        Vector3D term1 = (*this) * cosA;
        Vector3D term2 = k.cross(*this) * sinA;
        Vector3D term3 = k * (k.dot(*this) * (1.0 - cosA));
        return term1 + term2 + term3;
    }

    double length() const { return std::sqrt(x * x + y * y + z * z); }
    friend std::istream& operator>>(std::istream& is, Vector3D& v) {
        is >> v.x >> v.y >> v.z;
        return is;
    }
};

#endif
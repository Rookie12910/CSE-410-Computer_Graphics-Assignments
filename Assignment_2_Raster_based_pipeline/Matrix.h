#ifndef MATRIX_H
#define MATRIX_H
#include <cstring>
#include <cmath>
#include "Point.h"
#include "Triangle.h"

#define M_PI 3.14159265358979323846

class Matrix
{
public:
    double matrix[4][4];
    Matrix()
    {
        std::memset(matrix, 0, sizeof(matrix));
        for (int i = 0; i < 4; i++)
        {
            matrix[i][i] = 1;
        }
    }

    void translate(double tx, double ty, double tz)
    {
        matrix[0][3] = tx;
        matrix[1][3] = ty;
        matrix[2][3] = tz;
    }

    void scale(double sx, double sy, double sz)
    {
        matrix[0][0] = sx;
        matrix[1][1] = sy;
        matrix[2][2] = sz;
    }

    Point Rodriguez(Point p, Point a, double rad){
        Point r;
        r = p * cos(rad) + a.cross(p) * sin(rad) + a * (a.dot(p)) * (1 - cos(rad));
        return r;
    }

    void rotate(double angle, double ax, double ay, double az)
    {
        Point a(ax, ay, az);
        a.normalize();
        Point i(1, 0, 0);
        Point j(0, 1, 0);
        Point k(0, 0, 1);
        double rad = angle * M_PI / 180.0;
        Point C1 = Rodriguez(i, a, rad);
        Point C2 = Rodriguez(j, a, rad);
        Point C3 = Rodriguez(k, a, rad);
        matrix[0][0] = C1.x; matrix[0][1] = C2.x; matrix[0][2] = C3.x;
        matrix[1][0] = C1.y; matrix[1][1] = C2.y; matrix[1][2] = C3.y;
        matrix[2][0] = C1.z; matrix[2][1] = C2.z; matrix[2][2] = C3.z;

    }

    Point operator*(const Point &p)
    {
        double v1[4] = {0.0};
        double v2[4] = {p.x, p.y, p.z, p.n};
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 4; j++)
            {
                v1[i] += matrix[i][j] * v2[j];
            }
        }
        return Point(v1[0], v1[1], v1[2], v1[3]) / v1[3];
    }
    Triangle operator*(const Triangle &t)
    {
        Point a = *this * t.a;
        Point b = *this * t.b;
        Point c = *this * t.c;
        return Triangle(a, b, c);
    }
    Matrix operator*(const Matrix &m)
    {
        Matrix result;
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 4; j++)
            {
                result.matrix[i][j] = 0;
                for (int k = 0; k < 4; k++)
                {
                    result.matrix[i][j] += matrix[i][k] * m.matrix[k][j];
                }
            }
        }
        return result;
    }
};

#endif
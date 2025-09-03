#ifndef TRIANGLE_H
#define TRIANGLE_H
#include "Point.h"
#include <cstdlib>
#include <vector>
using namespace std;

class Color
{
public:
    int r, g, b;
    Color()
    {
        this->r = 0;
        this->g = 0;
        this->b = 0;
    }

    void setColor()
    {
        this->r = rand() % 256;
        this->g = rand() % 256;
        this->b = rand() % 256;
    }
};

class Triangle
{
public:
    Point a, b, c;
    Color color;
    Triangle(Point a, Point b, Point c)
    {
        this->a = a;
        this->b = b;
        this->c = c;
        color.setColor();
    }
    double get_minY()
    {
        return std::min(a.y, std::min(b.y, c.y));
    }
    double get_maxY()
    {
        return std::max(a.y, std::max(b.y, c.y));
    }

    void compute_xz_coordinate(Point &p1, Point &p2, double y, vector<pair<double,double>> &xz_coordinates)
    {
        if ((p1.y > y && p2.y > y) || (p1.y < y && p2.y < y) || (fabs(p1.y - p2.y) < 1e-7)) 
        {
            return; //no intersection
        }

        double t = (y - p1.y) / (p2.y - p1.y);
        double x = p1.x + t * (p2.x - p1.x);
        double z = p1.z + t * (p2.z - p1.z);
        xz_coordinates.push_back(make_pair(x, z));
       
    }
};

#endif
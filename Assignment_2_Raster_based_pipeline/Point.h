#ifndef POINT_H
#define POINT_H

#include <cmath>
class Point{
    public:
        double x,y,z,n;
        Point(double x, double y, double z,double n) {
            this->x = x;
            this->y = y;
            this->z = z;
            this->n = n;
        }
        Point(double x, double y, double z) {
            this->x = x;
            this->y = y;
            this->z = z;
            this->n = 1;
        }
        Point() {
            this->x = 0;
            this->y = 0;
            this->z = 0;
            this->n = 1;
        }
        Point(const Point& p) {
            this->x = p.x;
            this->y = p.y;
            this->z = p.z;
            this->n = p.n;
        }
        Point operator+(const Point& p){
            return Point(x + p.x, y + p.y, z + p.z);
        }
        Point operator-(const Point& p){
            return Point(x - p.x, y - p.y, z - p.z);
        }
        Point operator*(double c){
            return Point(x * c, y * c, z * c);
        }
        Point operator/(double n){
            return Point(x / n, y / n, z / n, n / n);
        }
        double len(){
            return std::sqrt(x * x + y * y + z * z);
        }
        void normalize(){
            double l = len();
                x /= l;
                y /= l;
                z /= l;
        }
        double dot(const Point& p){
            return x * p.x + y * p.y + z * p.z;
        }
        
        Point cross(const Point& p){
            return Point(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
        }

        
};

#endif

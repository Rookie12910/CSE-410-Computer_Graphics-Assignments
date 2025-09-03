#ifndef CLASSES_H
#define CLASSES_H

#include <GL/glut.h>
#include <bits/stdc++.h>
#include "2005117_vector3D.h"

using namespace std;

class Object;
class Light;

extern vector<Object*> objects;
extern vector<Light*> lights;
extern int recursion_level;

extern unsigned char* texture_data;
extern int texture_width, texture_height, texture_channels;



class Ray {
public:
    Vector3D start, dir;
    Ray(const Vector3D& start, const Vector3D& dir) : start(start), dir(dir) {
        this->dir.normalize();
    }
};

struct Color {
    double r, g, b;
    Color(){}
    Color(double r, double g, double b){
        this->r = r;
        this->g = g;
        this->b = b;
    }

    Color operator*(double val) const {
        return Color(r * val, g * val, b * val);
    }
    Color operator*(const Color& c) const {
        return Color(r * c.r, g * c.g, b * c.b);
    }
    Color operator+(const Color& c) const {
        return Color(r + c.r, g + c.g, b + c.b);
    }
    Color operator-(const Color& c) const {
        return Color(r - c.r, g - c.g, b - c.b);
    }
     Color operator/(double val) const {
        return Color(r / val, g / val, b / val);
    }

    friend istream& operator>>(istream& in, Color& c) {
        in >> c.r >> c.g >> c.b;
        return in;
    }
};


class Light {
public:
    Vector3D light_pos;
    Color color;
    Light(const Vector3D& pos, const Color& col) : light_pos(pos), color(col) {}
    virtual bool is_angle_valid(const Vector3D& dir) = 0;
};

class PointLight : public Light {
public:
    PointLight(const Vector3D& pos, const Color& col) : Light(pos, col) {}
    bool is_angle_valid(const Vector3D& dir) override {
        return true;
    }
};

class SpotLight : public Light {
public:
    Vector3D light_dir;
    double cutoff_angle;

    SpotLight(const Vector3D& pos, const Color& col, const Vector3D& dir, double cutoff)
        : Light(pos, col), light_dir(dir), cutoff_angle(cutoff) {}

    bool is_angle_valid(const Vector3D& dir) override {
        double angle = acos(dir.dot(this->light_dir * -1.0)) * 180.0 / M_PI;
        if (angle > this->cutoff_angle) return false;
        return true;
    }
};

class Object{
protected:
    Vector3D reference_point;
    Color color;
    double coEfficients[4]; // ambient, diffuse, specular, recursive
    int shine;

public:
    Object(){}
    Object(const Vector3D& ref_point) : reference_point(ref_point) {}
    virtual ~Object() {}
    virtual void draw() = 0;

    virtual double get_intersecting_t(const Ray& ray) = 0;
    virtual Vector3D getNormal(const Vector3D& point) = 0;

    double intersect(const Ray& ray, Color& out_color, int level) {
        double t = get_intersecting_t(ray);
        if (t <= 0) return -1.0;
        if (level == 0) return t;

        illuminate(ray, out_color, level, t);
        return t;
    }

    void illuminate(const Ray& ray, Color& out_color, int level, double t);

    void set_color(const Color& c ) {
        color = c;
    }
    void set_coefficients(double ambient, double diffuse, double specular,double reflection_coeff){
        coEfficients[0] = ambient;
        coEfficients[1] = diffuse;
        coEfficients[2] = specular;
        coEfficients[3] = reflection_coeff;
    }
    void set_shine(int shine){
        this->shine = shine;
    }
    
    virtual Color getColorAt(Vector3D point) {
		return this->color;
	}
};


class Sphere : public Object {
    Vector3D center;
    double radius;

public:
    Sphere(const Vector3D& center, double radius) : center(center), radius(radius) {}

    void draw() override {
        glColor3f(color.r, color.g, color.b);
        glPushMatrix();
        glTranslatef(center.x, center.y, center.z);
        glutSolidSphere(radius, 50, 50);
        glPopMatrix();
    }

    double get_intersecting_t(const Ray& ray) override {
        Vector3D ray_origin = ray.start - center;
        double a = 1.0; // normalized
        double b = 2 * ray.dir.dot(ray_origin);
        double c = ray_origin.dot(ray_origin) - radius * radius;
        double discriminant = b * b - (4 * a * c);

        if (discriminant < 0) return -1.0;

        double t1 = (-b - sqrt(discriminant)) / (2 * a);
        double t2 = (-b + sqrt(discriminant)) / (2 * a);

        if (t1 > 0) return t1;
        if (t2 > 0) return t2;
        return -1.0;
    }

    Vector3D getNormal(const Vector3D& point) override {
        Vector3D normal = point - center;
        normal.normalize();
        return normal;
    }
};

class Triangle : public Object {
    Vector3D a, b, c;
    double determinant(const double (&matrix)[3][3]) const {
        return matrix[0][0] * (matrix[1][1] * matrix[2][2] - matrix[1][2] * matrix[2][1]) -
               matrix[0][1] * (matrix[1][0] * matrix[2][2] - matrix[1][2] * matrix[2][0]) +
               matrix[0][2] * (matrix[1][0] * matrix[2][1] - matrix[1][1] * matrix[2][0]);
    }

public:
    Triangle(const Vector3D& a, const Vector3D& b, const Vector3D& c) : a(a), b(b), c(c) {}

    void draw() override {
        glColor3f(color.r, color.g, color.b);
        glBegin(GL_TRIANGLES);
        {
            glVertex3f(a.x, a.y, a.z);
            glVertex3f(b.x, b.y, b.z);
            glVertex3f(c.x, c.y, c.z);
        }
        glEnd();
    }

    double get_intersecting_t(const Ray& ray) override {
        double A_matrix[3][3] = {
            {-ray.dir.x, b.x - a.x, c.x - a.x},
            {-ray.dir.y, b.y - a.y, c.y - a.y},
            {-ray.dir.z, b.z - a.z, c.z - a.z}
        };
        double A_det = determinant(A_matrix);
        if (fabs(A_det) < 1e-9) {
            return -1.0;
        }
        double t_matrix[3][3] = {
            {ray.start.x - a.x, b.x - a.x, c.x - a.x},
            {ray.start.y - a.y, b.y - a.y, c.y - a.y},
            {ray.start.z - a.z, b.z - a.z, c.z - a.z}
        };
        double beta_matrix[3][3] = {
            {-ray.dir.x, ray.start.x - a.x, c.x - a.x},
            {-ray.dir.y, ray.start.y - a.y, c.y - a.y},
            {-ray.dir.z, ray.start.z - a.z, c.z - a.z}
        };
        double gamma_matrix[3][3] = {
            {-ray.dir.x, b.x - a.x, ray.start.x - a.x},
            {-ray.dir.y, b.y - a.y, ray.start.y - a.y},
            {-ray.dir.z, b.z - a.z, ray.start.z - a.z}
        };

        double t = determinant(t_matrix) / A_det;
        double beta = determinant(beta_matrix) / A_det;
        double gamma = determinant(gamma_matrix) / A_det;

        if (beta > 0 && gamma > 0 && (beta + gamma) < 1 && t > 0) {
            return t;
        }

        return -1.0;
    }

    Vector3D getNormal(const Vector3D& point) override {
        Vector3D normal = (b - a).cross(c - a);
        normal.normalize();
        return normal;
    }
};

class GeneralQuadric : public Object {
public:
    double coeffs[10]; // A, B, C, D, E, F, G, H, I, J
    Vector3D cube_reference_point;
    double length, width, height;

    GeneralQuadric(double c[10], Vector3D ref, double l, double w, double h) {
        for (int i = 0; i < 10; ++i) {
            coeffs[i] = c[i];
        }
        cube_reference_point = ref;
        length = l;
        width = w;
        height = h;
    }

    virtual void draw() override {
        // Drawing not required
    }

    double get_intersecting_t(const Ray& ray) override {
        double A = coeffs[0], B = coeffs[1], C = coeffs[2], D = coeffs[3], E = coeffs[4], F = coeffs[5], G = coeffs[6], H = coeffs[7], I = coeffs[8], J = coeffs[9];

        double a = A * ray.dir.x * ray.dir.x + B * ray.dir.y * ray.dir.y + C * ray.dir.z * ray.dir.z + D * ray.dir.x * ray.dir.y + E * ray.dir.x * ray.dir.z + F * ray.dir.y * ray.dir.z;

        double b = 2 * (A * ray.start.x * ray.dir.x + B * ray.start.y * ray.dir.y + C * ray.start.z * ray.dir.z) +
                   D * (ray.start.x * ray.dir.y + ray.start.y * ray.dir.x) +
                   E * (ray.start.x * ray.dir.z + ray.start.z * ray.dir.x) +
                   F * (ray.start.y * ray.dir.z + ray.start.z * ray.dir.y) +
                   G * ray.dir.x + H * ray.dir.y + I * ray.dir.z;

        double c = A * ray.start.x * ray.start.x + B * ray.start.y * ray.start.y + C * ray.start.z * ray.start.z +
                   D * ray.start.x * ray.start.y + E * ray.start.x * ray.start.z + F * ray.start.y * ray.start.z +
                   G * ray.start.x + H * ray.start.y + I * ray.start.z + J;

        double discriminant = b * b - (4 * a * c);

        if (discriminant < 0) {
            return -1.0;
        }

        double sqrt_discriminant = sqrt(discriminant);
        double t1 = (-b - sqrt_discriminant) / (2 * a);
        double t2 = (-b + sqrt_discriminant) / (2 * a);

        Vector3D intersection_point1 = ray.start + ray.dir * t1;
        Vector3D intersection_point2 = ray.start + ray.dir * t2;

        bool t1_valid = true;
        bool t2_valid = true;

        if (length > 0 && (intersection_point1.x < cube_reference_point.x || intersection_point1.x > cube_reference_point.x + length)) t1_valid = false;
        if (width > 0 && (intersection_point1.y < cube_reference_point.y || intersection_point1.y > cube_reference_point.y + width)) t1_valid = false;
        if (height > 0 && (intersection_point1.z < cube_reference_point.z || intersection_point1.z > cube_reference_point.z + height)) t1_valid = false;

        if (length > 0 && (intersection_point2.x < cube_reference_point.x || intersection_point2.x > cube_reference_point.x + length)) t2_valid = false;
        if (width > 0 && (intersection_point2.y < cube_reference_point.y || intersection_point2.y > cube_reference_point.y + width)) t2_valid = false;
        if (height > 0 && (intersection_point2.z < cube_reference_point.z || intersection_point2.z > cube_reference_point.z + height)) t2_valid = false;

        double t = -1.0;
        if (t1 > 0 && t1_valid) {
            t = t1;
        }
        if (t2 > 0 && t2_valid && (t < 0 || t2 < t)) {
            t = t2;
        }
        return t;
    }

    Vector3D getNormal(const Vector3D& point) override {
        double A = coeffs[0], B = coeffs[1], C = coeffs[2], D = coeffs[3], E = coeffs[4], F = coeffs[5], G = coeffs[6], H = coeffs[7], I = coeffs[8];
        double nx = 2*A*point.x + D*point.y + E*point.z + G;
        double ny = 2*B*point.y + D*point.x + F*point.z + H;
        double nz = 2*C*point.z + E*point.x + F*point.y + I;
        Vector3D normal(nx, ny, nz);
        normal.normalize();
        return normal;
    }
};

class Floor : public Object {
    double floor_width, tile_width;

public:
    Floor(double floor_width, double tile_width)
        :  Object(Vector3D(-floor_width / 2.0, -floor_width / 2.0, 0.0)),
           floor_width(floor_width), tile_width(tile_width) {}

    void draw() override {
        int tile_count = floor_width / tile_width;
        double start_x = -floor_width / 2.0;
        double start_y = -floor_width / 2.0;

        glPushMatrix();
        for (int i = 0; i < tile_count; i++) {
            double current_x = start_x + i * tile_width;
            for (int j = 0; j < tile_count; j++) {
                double current_y = start_y + j * tile_width;

                if ((i + j) % 2 == 0)
                    glColor3f(0.0f, 0.0f, 0.0f);  // Black tile
                else
                    glColor3f(1.0f, 1.0f, 1.0f);  // White tile

                glBegin(GL_QUADS);
                glVertex3f(current_x, current_y, 0.0f);
                glVertex3f(current_x + tile_width, current_y, 0.0f);
                glVertex3f(current_x + tile_width, current_y + tile_width, 0.0f);
                glVertex3f(current_x, current_y + tile_width, 0.0f);
                glEnd();
            }
        }
        glPopMatrix();
    }

    double get_intersecting_t(const Ray& ray) override {
        Vector3D normal(0, 0, 1);
        double t = - (ray.start.dot(normal)) / (ray.dir.dot(normal));

        if (t > 0) {
            Vector3D intersection_point = ray.start + ray.dir * t;
            if (fabs(intersection_point.x) <= floor_width / 2.0 && fabs(intersection_point.y) <= floor_width / 2.0) {
                return t;
            }
        }
        return -1.0;
    }

    Vector3D getNormal(const Vector3D& point) override {
        return Vector3D(0, 0, 1);
    }

    Color getColorAt(Vector3D point) override {
        if (!texture_data) {
            // If no texture is provided (checker-board)
            int tile_x = floor((point.x - reference_point.x) / tile_width);
            int tile_y = floor((point.y - reference_point.y) / tile_width);
            if ((tile_x + tile_y) % 2 == 0) {
                return Color(0.0, 0.0, 0.0); // Black tile
            } else {
                return Color(1.0, 1.0, 1.0); // White tile
            }
        }
        
        double relative_x = point.x - reference_point.x;
        double relative_y = point.y - reference_point.y;

        int tile_idx_x = floor(relative_x / tile_width);
        int tile_idx_y = floor(relative_y / tile_width);

        double u_in_tile = (relative_x / tile_width) - tile_idx_x;
        double v_in_tile = (relative_y / tile_width) - tile_idx_y;
        
        u_in_tile = fmax(0.0, fmin(1.0, u_in_tile));
        v_in_tile = fmax(0.0, fmin(1.0, v_in_tile));

        int tex_x = static_cast<int>(u_in_tile * (texture_width - 1));
        int tex_y = static_cast<int>(v_in_tile * (texture_height - 1));

        tex_x = fmax(0, fmin(texture_width - 1, tex_x));
        tex_y = fmax(0, fmin(texture_height - 1, tex_y));
        
        int final_tex_y = static_cast<int>((1.0 - v_in_tile) * (texture_height - 1)); 

        final_tex_y = fmax(0, fmin(texture_height - 1, final_tex_y));

        int index = (final_tex_y * texture_width + tex_x) * texture_channels;

        if (index < 0 || index + (texture_channels - 1) >= (texture_width * texture_height * texture_channels)) {
            // Fallback color in case of invalid index
            return Color(1.0, 0.0, 1.0); 
        }
        unsigned char r = texture_data[index];
        unsigned char g = (texture_channels >= 2) ? texture_data[index + 1] : r; 
        unsigned char b = (texture_channels >= 3) ? texture_data[index + 2] : r; 
        return Color(r / 255.0, g / 255.0, b / 255.0);
    }
};


void Object::illuminate(const Ray& ray, Color& out_color, int level, double t) {
    Vector3D intersectionPoint = ray.start + ray.dir * t;
    Color intersectionPointColor = getColorAt(intersectionPoint);
    Vector3D normal = getNormal(intersectionPoint);

    out_color = intersectionPointColor * this->coEfficients[0];

    for (Light* l : lights) {
        Vector3D light_dir = l->light_pos - intersectionPoint;
        double distance_to_light = light_dir.length();
        light_dir.normalize();

        if(!l->is_angle_valid(light_dir)) continue;

        Ray shadowRay(intersectionPoint + light_dir * 1e-5, light_dir);
        bool in_shadow = false;
        for (Object* obj : objects) {
            if(obj == this) continue;
            double t_shadow = obj->get_intersecting_t(shadowRay);
            if (t_shadow > 0 && t_shadow < distance_to_light) {
                in_shadow = true;
                break;
            }
        }

        if (!in_shadow) {
            double lambertValue = max(0.0, light_dir.dot(normal));
            Vector3D R = normal * 2.0 * normal.dot(light_dir) - light_dir;
            R.normalize();
            double phongValue = pow(max(0.0, R.dot(ray.dir * -1.0)), this->shine);

            out_color = out_color + l->color * this->coEfficients[1] * lambertValue * intersectionPointColor;
            out_color = out_color + l->color * this->coEfficients[2] * phongValue * intersectionPointColor;
        }
    }


    if (level < recursion_level) {
        Vector3D reflection_dir = ray.dir - normal * 2.0 * ray.dir.dot(normal);
        reflection_dir.normalize();
        Ray reflected_ray(intersectionPoint + reflection_dir * 1e-5, reflection_dir);

        double t_min_reflected = -1.0;
        Object* nearest_reflected = nullptr;

        for (Object* obj : objects) {
            if(obj == this) continue;
            double t_reflected = obj->get_intersecting_t(reflected_ray);
            if (t_reflected > 0 && (t_min_reflected < 0 || t_reflected < t_min_reflected)) {
                t_min_reflected = t_reflected;
                nearest_reflected = obj;
            }
        }

        if (nearest_reflected) {
            Color reflected_color(0,0,0);
            nearest_reflected->intersect(reflected_ray, reflected_color, level + 1);
            out_color = out_color + reflected_color * this->coEfficients[3];
        }
    }
}

#endif
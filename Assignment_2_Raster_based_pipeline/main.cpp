#include <iostream>
#include <fstream>
#include <stack>
#include <iomanip>
#include "Point.h"
#include "Triangle.h"
#include "Matrix.h"
#include "bitmap_image.hpp"
#include <vector>

using namespace std;
ifstream fin;
ofstream fout;

void stage1(stack<Matrix> &stk)
{
    fout.open("stage1.txt");
    string command;
    while (fin >> command)
    {
        if (command == "triangle")
        {
            double x1, y1, z1, x2, y2, z2, x3, y3, z3;
            fin >> x1 >> y1 >> z1 >> x2 >> y2 >> z2 >> x3 >> y3 >> z3;
            Point a(x1, y1, z1), b(x2, y2, z2), c(x3, y3, z3);
            Triangle t(a, b, c);
            t = stk.top() * t;
            fout << fixed << setprecision(7);
            fout << t.a.x << " " << t.a.y << " " << t.a.z << endl;
            fout << t.b.x << " " << t.b.y << " " << t.b.z << endl;
            fout << t.c.x << " " << t.c.y << " " << t.c.z << endl
                 << endl;
        }
        else if (command == "translate")
        {
            double tx, ty, tz;
            fin >> tx >> ty >> tz;
            Matrix m;
            m.translate(tx, ty, tz);
            stk.top() = stk.top() * m;
        }
        else if (command == "scale")
        {
            double sx, sy, sz;
            fin >> sx >> sy >> sz;
            Matrix m;
            m.scale(sx, sy, sz);
            stk.top() = stk.top() * m;
        }
        else if (command == "rotate")
        {
            double angle, ax, ay, az;
            fin >> angle >> ax >> ay >> az;
            Matrix m;
            m.rotate(angle, ax, ay, az);
            stk.top() = stk.top() * m;
        }
        else if (command == "push")
        {
            stk.push(stk.top());
        }
        else if (command == "pop")
        {
            stk.pop();
        }
        else if (command == "end")
        {
            break;
        }
        else
        {
            cout << "Unknown command: " << command << endl;
        }
    }
    fout.close();
}


void stage2(Point eye, Point look, Point up)
{
    fin.open("stage1.txt");
    fout.open("stage2.txt");
    Point l, r, u;
    Matrix T, R, V;
    l = look - eye;
    l.normalize();
    r = l.cross(up);
    r.normalize();
    u = r.cross(l);
    u.normalize();
    T.translate(-eye.x, -eye.y, -eye.z);
    R.matrix[0][0] = r.x;
    R.matrix[0][1] = r.y;
    R.matrix[0][2] = r.z;
    R.matrix[1][0] = u.x;
    R.matrix[1][1] = u.y;
    R.matrix[1][2] = u.z;
    R.matrix[2][0] = -l.x;
    R.matrix[2][1] = -l.y;
    R.matrix[2][2] = -l.z;
    V = R * T;

    double x1, y1, z1, x2, y2, z2, x3, y3, z3;
    while (fin >> x1 >> y1 >> z1 >> x2 >> y2 >> z2 >> x3 >> y3 >> z3)
    {
        Point a(x1, y1, z1), b(x2, y2, z2), c(x3, y3, z3);
        Triangle t(a, b, c);
        t = V * t;
        fout << fixed << setprecision(7);
        fout << t.a.x << " " << t.a.y << " " << t.a.z << endl;
        fout << t.b.x << " " << t.b.y << " " << t.b.z << endl;
        fout << t.c.x << " " << t.c.y << " " << t.c.z << endl
             << endl;
    }
    fin.close();
    fout.close();
}

void stage3(double fovY, double aspectRatio, double near, double far)
{
    fin.open("stage2.txt");
    fout.open("stage3.txt");
    double fovX = fovY * aspectRatio;
    double t = near * tan(fovY * M_PI / 360.0);
    double r = near * tan(fovX * M_PI / 360.0);
    Matrix P;
    P.matrix[0][0] = near / r;
    P.matrix[1][1] = near / t;
    P.matrix[2][2] = -(far + near) / (far - near);
    P.matrix[2][3] = -(2 * far * near) / (far - near);
    P.matrix[3][2] = -1;
    P.matrix[3][3] = 0;

    double x1, y1, z1, x2, y2, z2, x3, y3, z3;
    while (fin >> x1 >> y1 >> z1 >> x2 >> y2 >> z2 >> x3 >> y3 >> z3)
    {
        Point a(x1, y1, z1), b(x2, y2, z2), c(x3, y3, z3);
        Triangle t(a, b, c);
        t = P * t;
        fout << fixed << setprecision(7);
        fout << t.a.x << " " << t.a.y << " " << t.a.z << endl;
        fout << t.b.x << " " << t.b.y << " " << t.b.z << endl;
        fout << t.c.x << " " << t.c.y << " " << t.c.z << endl
             << endl;
    }
    fin.close();
    fout.close();
}

void stage4()
{
    fin.open("config.txt");
    int screen_width, screen_height;
    double x_min, x_max, y_min, y_max, z_min, z_max;
    fin >> screen_width >> screen_height;
    fin >> x_min >> y_min >> z_min >> z_max;
    fin.close();
    x_max = -x_min;
    y_max = -y_min;
    fin.open("stage3.txt");
    fout.open("z_buffer.txt");

    double dx = (x_max - x_min) / screen_width;
    double dy = (y_max - y_min) / screen_height;
    double Top_Y = y_max - dy / 2;
    double Left_X = x_min + dx / 2;

    vector<vector<double>> z_buffer(screen_height, vector<double>(screen_width, z_max));
    bitmap_image image(screen_width, screen_height);
    image.set_all_channels(0, 0, 0);

    double x1, y1, z1, x2, y2, z2, x3, y3, z3;
    while (fin >> x1 >> y1 >> z1 >> x2 >> y2 >> z2 >> x3 >> y3 >> z3)
    {
        
        Point a(x1, y1, z1), b(x2, y2, z2), c(x3, y3, z3);
        Triangle t(a, b, c);
        double minY = std::max(y_min, t.get_minY());
        double maxY = std::min(y_max, t.get_maxY());

        int top_scanline = (int)((Top_Y - maxY) / dy);
        int bottom_scanline = (int)((Top_Y - minY) / dy);

        // Ensures scanlines are within bounds
        top_scanline = max(0, top_scanline);
        bottom_scanline = min(screen_height - 1, bottom_scanline);
        
        for (int row = top_scanline; row < bottom_scanline; row++)
        {
            double y = Top_Y - row * dy;
            vector<pair<double, double>> xz_coordinates;

            // Gets the x  & z coordinates of intersection points between the triangle and the scanline
            t.compute_xz_coordinate(t.a, t.b, y, xz_coordinates);
            t.compute_xz_coordinate(t.b, t.c, y, xz_coordinates);
            t.compute_xz_coordinate(t.c, t.a, y, xz_coordinates);
            
            if (xz_coordinates.size() < 2)
            {
                continue;
            }
            sort(xz_coordinates.begin(), xz_coordinates.end());
            double minX = std::max(x_min, xz_coordinates[0].first);
            double maxX = std::min(x_max, xz_coordinates[xz_coordinates.size() - 1].first);

            double minZ = xz_coordinates[0].second;
            double maxZ = xz_coordinates[xz_coordinates.size() - 1].second;

            int left_col = (int)round((minX - Left_X) / dx);
            int right_col = (int)round((maxX - Left_X) / dx);

            // Ensures columns are within bounds
            left_col = max(0, left_col);
            right_col = min(screen_width - 1, right_col);
           
            for (int col = left_col; col < right_col; col++)
            {
             
                double x = Left_X + col * dx;
                double z;
                if (fabs(maxX - minX) < 1e-7)
                {
                    z = minZ;
                }
                else
                {
                    z = minZ + (maxZ - minZ) * (x - minX) / (maxX - minX);
                }

                if (z < z_buffer[row][col] && z > z_min)
                {
                    z_buffer[row][col] = z;
                    image.set_pixel(col, row, t.color.r, t.color.g, t.color.b);
                }
            }
        }
    }

    image.save_image("out.bmp");

    for (int i = 0; i < screen_height; i++)
    {
        for (int j = 0; j < screen_width; j++)
        {
           
            if (z_buffer[i][j] < z_max)
            { 
                fout << fixed << setprecision(6) << z_buffer[i][j] << "\t";
            }
        }
        fout << endl;
    }

    fin.close();
    fout.close();
}

int main()
{
    fin.open("scene.txt");
    Point eye, look, up;
    Point l, r, u;
    double fovY, aspectRatio, near, far;
    fin >> eye.x >> eye.y >> eye.z;
    fin >> look.x >> look.y >> look.z;
    fin >> up.x >> up.y >> up.z;
    fin >> fovY >> aspectRatio >> near >> far;

    stack<Matrix> stk;
    Matrix I;
    stk.push(I);
    stage1(stk);
    fin.close();
    stage2(eye, look, up);
    stage3(fovY, aspectRatio, near, far);
    stage4();

    return 0;
}
#include <GL/freeglut.h>
#include <GL/glut.h>
#include <bits/stdc++.h>
#include "2005117_camera.h"
#include "2005117_vector3D.h"
#include "2005117_classes.h"
#include "bitmap_image.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

using namespace std;

vector<Object*> objects;
vector<Light*> lights;
int recursion_level;

unsigned char* texture_data = nullptr;
int texture_width, texture_height, texture_channels;

Camera camera(Vector3D(125, -125, 125), Vector3D(0, 0, 0), Vector3D(0, 0, 1));
int pixels;

void load_data(const string& filename){
    ifstream fin(filename);
    if(!fin.is_open()){
        cout<<"File not found"<<endl;
        return;
    }

    Object* floor = new Floor(1000,20);
    floor->set_coefficients(0.5, 0.5, 0.5, 0.5);
    floor->set_shine(1);
    objects.push_back(floor);

    fin >> recursion_level >> pixels;
    int num_of_objects;
    fin >> num_of_objects;

    for(int i = 0; i< num_of_objects; i++){
        string shape;
        fin >> shape;
        Object* new_object = nullptr;

        if(shape=="sphere"){
            Vector3D center;
            double radius;
            fin >> center >> radius;
            new_object = new Sphere(center,radius);
        }
        else if(shape == "triangle"){
            Vector3D a, b, c;
            fin >> a >> b >> c;
            new_object = new Triangle(a, b, c);
        }
        else if (shape == "general") {
            double coeffs[10];
            for (int j = 0; j < 10; ++j) {
                fin >> coeffs[j];
            }
            Vector3D ref_point;
            double l, w, h;
            fin >> ref_point >> l >> w >> h;
            new_object = new GeneralQuadric(coeffs, ref_point, l, w, h);
        }
        else {
            cout << "Unknown object type";
            return;
        }

        Color color;
        fin >> color;
        double ambient, diffuse, specular, reflection_coeff;
        fin >> ambient >> diffuse >> specular >> reflection_coeff;
        int shine;
        fin >> shine;

        new_object->set_color(color);
        new_object->set_coefficients(ambient, diffuse, specular, reflection_coeff);
        new_object->set_shine(shine);

        objects.push_back(new_object);
    }

    int num_of_point_lights;
    fin >> num_of_point_lights;
    for(int i = 0; i<num_of_point_lights; i++) {
        Vector3D light_pos;
        Color color;
        fin >> light_pos;
        fin >> color;

        Light* p = new PointLight(light_pos, color);
        lights.push_back(p);
    }

    int num_of_spot_lights;
    fin >> num_of_spot_lights;
    for(int i = 0; i<num_of_spot_lights; i++) {
        Vector3D light_pos, light_dir;
        Color color;
        double cutoff_angle;
        fin >> light_pos;
        fin >> color;
        fin >> light_dir;
        fin >> cutoff_angle;

        Light* s = new SpotLight(light_pos,color,light_dir,cutoff_angle);
        lights.push_back(s);
    }


    fin.close();

}

void load_texture(const char* texture_filename) {

    texture_data = stbi_load(texture_filename, &texture_width, &texture_height, &texture_channels, 0);
    if (texture_data) {
        cout << "Texture loaded successfully: " << texture_width << "x" << texture_height << " | " << texture_channels << " channels" << endl;
    } else {
        cout << "Failed to load texture." << endl;
    }
}

void capture() {
    static int image_count = 1;
    int imageWidth = pixels, imageHeight = pixels;
    bitmap_image image(imageWidth, imageHeight);

    image.set_all_channels(0, 0, 0);

    double viewAngle = 80.0;
    double windowWidth = 1.0, windowHeight = 1.0;
    double aspect = 1.0;

    double planeDistance = (windowHeight / 2.0) / tan((viewAngle * M_PI / 180.0) / 2.0);

    Vector3D l = camera.view_direction;
    l.normalize();
    Vector3D r = camera.right_direction;
    r.normalize();
    Vector3D u = camera.up;
    u.normalize();

    Vector3D topleft = camera.eye + l * planeDistance - r * (windowWidth / 2.0) + u * (windowHeight / 2.0);

    double du = windowWidth / imageWidth;
    double dv = windowHeight / imageHeight;


    topleft = topleft + r * (0.5 * du) - u * (0.5 * dv);

    for (int i = 0; i < imageWidth; i++) {
        for (int j = 0; j < imageHeight; j++) {
            Vector3D curPixel = topleft + r * (i * du) - u * (j * dv);
            Vector3D rayDir = curPixel - camera.eye;
            rayDir.normalize();
            Ray ray(camera.eye, rayDir);

            double tMin = -1.0;
            Object* nearest = nullptr;

            for (Object* obj : objects) {
                double t = obj->get_intersecting_t(ray);
                if (t > 0 && (t < tMin || tMin < 0)) {
                    tMin = t;
                    nearest = obj;
                }
            }

            if (nearest) {
                Color pixelColor(0, 0, 0);
                nearest->intersect(ray, pixelColor, 1);
                pixelColor.r = min(1.0, max(0.0, pixelColor.r));
                pixelColor.g = min(1.0, max(0.0, pixelColor.g));
                pixelColor.b = min(1.0, max(0.0, pixelColor.b));
                image.set_pixel(i, j, static_cast<int>(pixelColor.r * 255), static_cast<int>(pixelColor.g * 255), static_cast<int>(pixelColor.b * 255));
            }
        }
    }

    string output_img = "Output_1" + to_string(image_count) + ".bmp";
    image.save_image(output_img);
    cout << "Saved image: " << output_img << endl;
    image_count++;
}

void init() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(80.0, 1.0, 1.0, 500.0);
}

void display(){
    glEnable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(camera.eye.x, camera.eye.y, camera.eye.z,
              camera.look_at.x, camera.look_at.y, camera.look_at.z,
              camera.up.x, camera.up.y, camera.up.z);

    for(Object* object : objects){
        object->draw();
    }

    glutSwapBuffers();
}

void idle() { glutPostRedisplay(); }

void handle_keys(unsigned char key, int x, int y) {
    switch (key) {
        case '0':
            capture();
            break;
        case '1':
            camera.look_left();
            break;
        case '2':
            camera.look_right();
            break;
        case '3':
            camera.look_up();
            break;
        case '4':
            camera.look_down();
            break;
        case '5':
            camera.tilt_clockwise();
            break;
        case '6':
            camera.tilt_counterclockwise();
            break;
        default:
            printf("Unknown key pressed\n");
            break;
    }
}

void handle_special_keys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP:
            camera.move_forward();
            break;
        case GLUT_KEY_DOWN:
            camera.move_backward();
            break;
        case GLUT_KEY_LEFT:
            camera.move_left();
            break;
        case GLUT_KEY_RIGHT:
            camera.move_right();
            break;
        case GLUT_KEY_PAGE_UP:
            camera.move_up();
            break;
        case GLUT_KEY_PAGE_DOWN:
            camera.move_down();
            break;
        default:
            printf("Unknown key pressed\n");
            break;
    }
}

int main(int argc, char **argv){
    string file_name = "scene.txt"; 
    glutInit(&argc, argv);
    glutInitWindowSize(768, 768);
    glutInitWindowPosition(100, 100);
    glEnable(GLUT_MULTISAMPLE);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_MULTISAMPLE);
    glutCreateWindow("Ray Tracing");
    glutDisplayFunc(display);
    glutKeyboardFunc(handle_keys);
    glutSpecialFunc(handle_special_keys);
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_CONTINUE_EXECUTION);
    glutIdleFunc(idle);
    init();
    load_data(file_name);
    if (argc > 1) {
        load_texture(argv[1]);
    } else {
        cout << "No texture file provided. Using default checkerboard floor." << endl;
    }
    glutMainLoop();

    if (texture_data) {
        stbi_image_free(texture_data);
    }

    return 0;
}
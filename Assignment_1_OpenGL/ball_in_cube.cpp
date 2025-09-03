#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <cstdio>
#include "Vector.cpp"
#include "camera.cpp"

// Camera parameters
Vector eye(15, 0, 15);
Vector lookt_at(0, 0, 0);
Vector up(0, 1, 0);
Camera camera(eye, lookt_at, up);

// Simulation state
bool simRunning = false;
bool showArrow = false;

// Physics parameters
float initialSpeed = 5.0f;      
const float gravity = 9.8f;      
const float restitution = 0.75f; 

// Ball state
Vector ballPos, ballVel;
float ballRadius = 0.3f;
Vector spinAxis(0, 1, 0);
float spinAngle = 0.0f;


int lastTime = 0;

Vector randomUpwardDir()
{
    Vector v(
        (std::rand() / float(RAND_MAX)) - 0.5f,
        1.0f,
        (std::rand() / float(RAND_MAX)) - 0.5f
     );
     v.normalize();
     return v;  
}

void resetBall()
{
    ballPos = {0, 1.0f, 0};
    Vector dir = randomUpwardDir();
    ballVel = {dir.x * initialSpeed, dir.y * initialSpeed, dir.z * initialSpeed};
    spinAxis = {0, 1, 0};
    spinAngle = 0.0f;
    simRunning = false;
}

void updatePhysics()
{
    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = (now - lastTime) * 0.001f;
    lastTime = now;
    if (!simRunning)
        return;

    ballVel.y -= gravity * dt;
    ballPos.x += ballVel.x * dt;
    ballPos.y += ballVel.y * dt;
    ballPos.z += ballVel.z * dt;

    const float B = 5.0f - ballRadius;

    // X walls
    if (ballPos.x > B)
    {
        ballPos.x = B;
        ballVel.x *= -restitution;
    }
    if (ballPos.x < -B)
    {
        ballPos.x = -B;
        ballVel.x *= -restitution;
    }

    // Z walls
    if (ballPos.z > B)
    {
        ballPos.z = B;
        ballVel.z *= -restitution;
    }
    if (ballPos.z < -B)
    {
        ballPos.z = -B;
        ballVel.z *= -restitution;
    }

    // Y walls 
    if (ballPos.y < -B)
    {
        ballPos.y = -B;
        ballVel.y *= -restitution;
    }
    if (ballPos.y > B)
    {
        ballPos.y = B;
        ballVel.y *= -restitution;
    }

    Vector horiz(ballVel.x, 0, ballVel.z);
    float speedH = std::sqrt(horiz.x * horiz.x + horiz.z * horiz.z);
    if (speedH > 1e-3f)
    {
        Vector axis (horiz.z, 0, -horiz.x);
        axis.normalize();
        float angle = (speedH * dt / ballRadius) * (180.0f / M_PI);
        spinAxis = axis;
        spinAngle += angle;
    }
}


void drawFloor()
{
    const float B = 5.0f; 
    const int N = 20;     
    const float cell_width = (2 * B) / N;
    glBegin(GL_QUADS);
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            bool white = ((i + j) & 1) == 0;
            float c = white ? 1.0f : 0.0f;
            glColor3f(c, c, c);
            float x = -B + i * cell_width;
            float z = -B + j * cell_width;
            glVertex3f(x, -B, z);
            glVertex3f(x + cell_width, -B, z);
            glVertex3f(x + cell_width, -B, z + cell_width);
            glVertex3f(x, -B, z + cell_width);
        }
    }
    glEnd();
}


void drawWalls()
{
    const float B = 5.0f;
    // +Y wall (Ceiling-lightcoral)
    glColor3f(0.96f, 0.64f, 0.58f);
    glBegin(GL_QUADS);
    glVertex3f(-B, B, -B);
    glVertex3f(B, B, -B);
    glVertex3f(B, B, B);
    glVertex3f(-B, B, B);
    glEnd();
    // +X wall (green)
    glColor3f(0.14f, 0.44f, 0.45f);
    glBegin(GL_QUADS);
    glVertex3f(B, -B, -B);
    glVertex3f(B, B, -B);
    glVertex3f(B, B, B);
    glVertex3f(B, -B, B);
    glEnd();
    // -X wall (blue)
    glColor3f(0.2f, 0.2f, 0.8f);
    glBegin(GL_QUADS);
    glVertex3f(-B, -B, B);
    glVertex3f(-B, B, B);
    glVertex3f(-B, B, -B);
    glVertex3f(-B, -B, -B);
    glEnd();
    // +Z wall (yellow)
    glColor3f(0.9f, 0.91f, 0.58f);
    glBegin(GL_QUADS);
    glVertex3f(-B, -B, B);
    glVertex3f(B, -B, B);
    glVertex3f(B, B, B);
    glVertex3f(-B, B, B);
    glEnd();
    // -Z wall (Olive)
    glColor3f(0.62f, 0.61f, 0.09f);
    glBegin(GL_QUADS);
    glVertex3f(B, -B, -B);
    glVertex3f(-B, -B, -B);
    glVertex3f(-B, B, -B);
    glVertex3f(B, B, -B);
    glEnd();
}

void drawBall(const Vector& pos, float radius, int slices, int stacks) {
    glPushMatrix();
      glTranslatef(pos.x, pos.y, pos.z);
      glRotatef(spinAngle, spinAxis.x, spinAxis.y, spinAxis.z);
      for (int i = 0; i < stacks; ++i) {
          float lat0 = M_PI * (-0.5f + float(i)   / stacks);
          float lat1 = M_PI * (-0.5f + float(i+1) / stacks);
          float z0   = radius * sin(lat0), zr0 = radius * cos(lat0);
          float z1   = radius * sin(lat1), zr1 = radius * cos(lat1);

          if (i % 2 == 0)  glColor3f(1, 0, 0);
          else  glColor3f(0, 0, 1);

          glBegin(GL_QUAD_STRIP);
          for (int j = 0; j <= slices; ++j) {
              float lng = 2 * M_PI * j / slices;
              float x   = cos(lng), y = sin(lng);
              glVertex3f(x * zr0, y * zr0, z0);
              glVertex3f(x * zr1, y * zr1, z1);
          }
          glEnd();
      }

    glPopMatrix();
}


void drawArrow()
{
    if (!showArrow) return;
    Vector v = ballVel;
    float len = std::sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
    if (len < 0.1f) return;
    v.normalize();
    glLineWidth(2.0f);
    glColor3f(1,1,0);
    glBegin(GL_LINES);
      glVertex3f(ballPos.x, ballPos.y, ballPos.z);
      glVertex3f(ballPos.x + v.x * (len - 0.2f),
                 ballPos.y + v.y * (len - 0.2f),
                 ballPos.z + v.z * (len - 0.2f));
    glEnd();

    float headLen   = 0.2f;   
    float headWidth = 0.1f; 

    Vector tip = { ballPos.x + v.x * len,
                   ballPos.y + v.y * len,
                   ballPos.z + v.z * len };
    Vector base = { ballPos.x + v.x * (len - headLen),
                    ballPos.y + v.y * (len - headLen),
                    ballPos.z + v.z * (len - headLen) };
    Vector up = {0,1,0};
    Vector side = up.cross(v);
    side.normalize();
    Vector p1 = base + side * headWidth;
    Vector p2 = base - side * headWidth;

    glBegin(GL_TRIANGLES);
      glColor3f(1,1,0);
      glVertex3f(tip.x,  tip.y,  tip.z);
      glVertex3f(p1.x,   p1.y,   p1.z);
      glVertex3f(p2.x,   p2.y,   p2.z);
    glEnd();
}


// GLUT display callback
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(camera.eye.x, camera.eye.y, camera.eye.z,
              camera.look_at.x, camera.look_at.y, camera.look_at.z,
              camera.up.x, camera.up.y, camera.up.z);
    drawFloor();
    drawWalls();
    drawBall(ballPos,ballRadius,24,24);
    drawArrow();

    glutSwapBuffers();
}

void idle()
{
    updatePhysics();
    glutPostRedisplay();
}

void specialKeyListener(int key, int x, int y)
{
    switch (key)
    {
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

void keyboardListener(unsigned char key, int x, int y)
{
    switch (key)
    {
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
        case 'w':
            camera.move_up_same_ref();
            break;
        case 's':
            camera.move_down_same_ref();
            break;

    case ' ': 
        simRunning = !simRunning;
        break;
    case 'r': 
        resetBall();
        break;
    case '+':
        initialSpeed += 1.0f;
        printf("Speed = %.1f m/s\n", initialSpeed);
        break;
    case '-':
        initialSpeed = std::max(0.0f, initialSpeed - 1.0f);
        printf("Speed = %.1f m/s\n", initialSpeed);
        break;

    case 'v':
        showArrow = !showArrow;
        break;
    default:
        printf("Unknown key pressed\n");
        break;
    }
}

void reshape(int w, int h)
{
    if (h == 0)
        h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / h, 0.1f, 100.0f);
}

void initGL()
{
    glClearColor(0, 0, 0, 1);
    glEnable(GL_DEPTH_TEST);
}

int main(int argc, char **argv)
{
    std::srand(std::time(nullptr));
    resetBall();
    lastTime = glutGet(GLUT_ELAPSED_TIME);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Bouncing Ball Simulation");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(specialKeyListener);
    glutKeyboardFunc(keyboardListener);
    glutIdleFunc(idle);

    initGL();
    glutMainLoop();
    return 0;
}

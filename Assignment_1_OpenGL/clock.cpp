#include <GL/glut.h>
#include <sys/time.h>
#include <cmath>

const float PI = 3.14159265358979323846;

void drawCircle(float radius) {
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i++) {
        float angle = i * PI / 180;
        glVertex2f(radius * cos(angle), radius * sin(angle));
    }
    glEnd();
}


void drawMarkers() {
    for (int i = 0; i < 60; ++i) {
        float angle = i * 6 * PI / 180;
        float x1 = 0.9f * cos(angle);
        float y1 = 0.9f * sin(angle);
        float x2 = (i % 5 == 0 ? 0.75f : 0.85f) * cos(angle);
        float y2 = (i % 5 == 0 ? 0.75f : 0.85f) * sin(angle);

        glLineWidth(i % 5 == 0 ? 3 : 1);
        glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glEnd();
    }
}

void drawCenterCircle(float radius) {
    glColor3f(1.0f, 1.0f, 1.0f); 
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f); 
    for (int i = 0; i <= 360; i++) {
        float angle = i * PI / 180.0f;
        float x = radius * cos(angle);
        float y = radius * sin(angle);
        glVertex2f(x, y);
    }
    glEnd();
}


void drawHand(float angle, float length, float width) {
    glLineWidth(width);
    glBegin(GL_LINES);
    glVertex2f(0, 0);
    glVertex2f(length * cos(angle), length * sin(angle));
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawCircle(1.0f);   
    drawMarkers();      
     
    struct timeval tv;
    gettimeofday(&tv, NULL);
    time_t rawtime = tv.tv_sec;
    struct tm *ltm = localtime(&rawtime);

    int hour = ltm->tm_hour % 12;
    int minute = ltm->tm_min;
    int second = ltm->tm_sec;
    float milli = tv.tv_usec / 1000000.0f;

    
    float secondSmooth = second + milli;

    
    float secAngle = (90 - secondSmooth * 6) * PI / 180;
    float minAngle = (90 - (minute * 6 + secondSmooth * 0.1)) * PI / 180;
    float hourAngle = (90 - (hour * 30 + minute * 0.5 + secondSmooth * (0.5 / 60))) * PI / 180;

    
    glColor3f(1.0f, 0.0f, 0.0f);
    drawHand(secAngle, 0.9f, 1);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawHand(minAngle, 0.7f, 3);

    glColor3f(0.98f, 0.93f, 0.898f);
    drawHand(hourAngle, 0.5f, 5);

    drawCenterCircle(0.03f);

    glutSwapBuffers();
}


void update(int value) {
    glutPostRedisplay();
    glutTimerFunc(16, update, 0); 
}

void init() {
    glClearColor(0.039,0.129,0.231, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.2, 1.2, -1.2, 1.2);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Real-Time Analog Clock");

    init();
    glutDisplayFunc(display);
    glutTimerFunc(0, update, 0);

    glutMainLoop();
    return 0;
}

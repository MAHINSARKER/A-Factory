#include <GL/gl.h>
#include <GL/glut.h>
#include <windows.h>
#include <GL/glu.h>
#include <ctime>
#include <cmath>
#include <iostream>

// Global pause flag
bool animationPaused = false;
GLfloat position = 0.0f;
GLfloat speed = 0.1f;
bool isDay = true; // <-- use this for day/night
#define MAX_DROPS 8000
float dropX[MAX_DROPS];
float dropY[MAX_DROPS];
float dropSpeed[MAX_DROPS];
int dropCount = 0;
float globalRainSpeed = 0.17f;
bool rainOn = false;
void drawDrops() {
    glColor3f(0.2f, 0.4f, 1.0f);
    glLineWidth(2.0f);
    for (int i = 0; i < dropCount; ++i) {
        glBegin(GL_LINES);
        glVertex2f(dropX[i], dropY[i]);
        glVertex2f(dropX[i], dropY[i] - 0.6f);
        glEnd();
    }
}

float cargo_ship_move = 0.0f;
float oil_ship_move = 0.0f;
float car_lane1_move = 0.0f; // rightward
float car_lane2_move = 0.0f; // leftward
float cloud_move = 0.0f;
float smoke_offset_c5 = 0.0f;
float smoke_offset_c6 = 0.0f;
float smoke_offset_c7 = 0.0f;
float smoke_offset_c8 = 0.0f;
float smoke_offset_c9 = 0.0f;

// Add these variables for smoke animation
float smoke_offset_c1 = 0.0f;
float smoke_offset_c2 = 0.0f;
float smoke_offset_c3 = 0.0f;
float smoke_offset_c4 = 0.0f;

const int NUM_CARS = 6;

// Lane 1: rightward (lower lane, y = 0.30f)
float car1_x[NUM_CARS]     = {-16.0f, -10.0f, -4.0f, 2.0f, 8.0f, 14.0f};
float car1_speed[NUM_CARS] = { 0.13f,  0.08f, 0.03f, 0.06f, 0.02f, 0.10f};
float car1_y[NUM_CARS]     = {0.30f, 0.30f, 0.30f, 0.30f, 0.30f, 0.30f};
float car1_color[NUM_CARS][3] = {
    {255, 0, 0}, {0, 255, 0}, {0, 0, 255},
    {255, 255, 0}, {255, 105, 180}, {255, 140, 0}
};

// Lane 2: leftward (upper lane, y = 1.90f)
float car2_x[NUM_CARS]     = { 14.0f,  8.0f, 2.0f, -4.0f, -10.0f, -16.0f};
float car2_speed[NUM_CARS] = {-0.10f, -0.02f, -0.06f, -0.03f, -0.08f, -0.13f};
float car2_y[NUM_CARS]     = {1.90f, 1.90f, 1.90f, 1.90f, 1.90f, 1.90f};
float car2_color[NUM_CARS][3] = {
    {128, 128, 0}, {128, 0, 128}, {255, 255, 255},
    {0, 255, 127}, {255, 0, 255}, {0, 255, 255}
};

void init() {
    // Set to day color on start
    glClearColor(146.00f / 255.0f, 161.00f / 255.0f, 164.00f / 255.0f, 1.00f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-20.00f, 20.00f, -10.00f, 15.00f, -1.00f, 1.00f);
    glMatrixMode(GL_MODELVIEW);
}
void handleMouse(int button, int state, int x, int y) {
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        animationPaused = true;
    }
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        animationPaused = false;
    }
}
void drawCircle(float radius, float xc, float yc, float r, float g, float b) {
    glColor3f(r / 255.0f, g / 255.0f, b / 255.0f); // Set color before glBegin
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++) {
        float pi = 3.1416f;
        float angle = (i * 2.0f * pi) / 200.0f;
        float x = radius * cos(angle);
        float y = radius * sin(angle);
        glVertex2f(x + xc, y + yc);
    }
    glEnd();
}
void drawSmoke(float base_x, float base_y, float &offset) {
    float alpha = 0.4f; // Light smoke
    // You can use glEnable(GL_BLEND) and glBlendFunc if you want transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    for (int i = 0; i < 3; ++i) {
        float puff_x = base_x + ((rand() % 10) - 5) * 0.05f; // random jitter
        float puff_y = base_y + offset + i * 0.7f;
        float size = 0.4f + 0.2f * i;
        glColor4f(220.0f/255, 220.0f/255, 220.0f/255, alpha * (1.0f - i * 0.3f));
        drawCircle(size, puff_x, puff_y, 220, 220, 220); // light gray
    }
    glDisable(GL_BLEND);
}

void drawSun() {
    // Draw sun at top right
    drawCircle(2.0f, 15.5f, 12.0f, 255, 232, 94);
}

void drawMoon() {
    // Main moon body
    drawCircle(1.3f, 15.5f, 12.0f, 230, 230, 230);
    // Crescent shadow
    drawCircle(1.15f, 15.8f, 12.2f, 23, 33, 56); // Use night sky color for crescent effect
}

void drawSky4() {
    glBegin(GL_QUADS);
    if (rainOn) {
        // Clear blue sky during rain
        glColor3f(40.0f/255.0f, 130.0f/255.0f, 178.0f/255.0f); // Same as pramanik.cpp
    } else if (!isDay) {
        glColor3f(0.09f, 0.13f, 0.22f);  // (23, 33, 56) as RGB
    } else {
        glColor3f(146.0f/255.0f, 161.0f/255.0f, 164.0f/255.0f);
    }
    glVertex2f(-20.00f, 15.00f);
    glVertex2f(-20.00f, 1.20f);
    glVertex2f(20.00f, 1.20f);
    glVertex2f(20.00f, 15.00f);
    glEnd();

    if (isDay && !rainOn) {
        drawSun();
    } else if (!isDay) {
        drawMoon();
    }
}



void ground() {
    glColor3ub(101, 171, 55);
    glBegin(GL_POLYGON);
    glVertex2f(-20.00f, -6.68f);
    glVertex2f(-20.00f, -10.00f);
    glVertex2f(20.00f, -10.00f);
    glVertex2f(20.00f, -6.88f);
    glVertex2f(17.11f, -6.82f);
    glVertex2f(13.62f, -6.21f);
    glVertex2f(11.38f, -5.72f);
    glVertex2f(9.46f, -5.81f);
    glVertex2f(6.93f, -6.44f);
    glVertex2f(4.95f, -6.63f);
    glVertex2f(1.74f, -6.82f);
    glVertex2f(-2.03f, -6.30f);
    glVertex2f(-2.79f, -6.25f);
    glVertex2f(-6.46f, -6.77f);
    glVertex2f(-10.14f, -6.63f);
    glVertex2f(-12.50f, -6.35f);
    glEnd();
}

void dirtyRiver() {
    if (rainOn) {
        glColor3ub(70, 153, 164); // Rainy color
    } else {
        glColor3ub(117, 181, 133); // Normal color
    }
    glBegin(GL_POLYGON);
    glVertex2f(-20.00f, -2.00f);
    glVertex2f(-20.00f, -6.68f);
    glVertex2f(-12.50f, -6.35f);
    glVertex2f(-10.14f, -6.63f);
    glVertex2f(-6.46f, -6.77f);
    glVertex2f(-2.79f, -6.25f);
    glVertex2f(-2.03f, -6.30f);
    glVertex2f(1.74f, -6.82f);
    glVertex2f(4.95f, -6.63f);
    glVertex2f(6.93f, -6.44f);
    glVertex2f(9.46f, -5.81f);
    glVertex2f(11.38f, -5.72f);
    glVertex2f(13.62f, -6.21f);
    glVertex2f(17.11f, -6.82f);
    glVertex2f(20.00f, -6.88f);
    glVertex2f(20.00f, -2.00f);
    glEnd();
}

void brokenPartRiver() {
    glColor3ub(141, 52, 51);
    glBegin(GL_POLYGON);
    glVertex2f(-20.00f, 0.00f);
    glVertex2f(-20.00f, -2.00f);
    glVertex2f(20.00f, -2.00f);
    glVertex2f(20.00f, 0.00f);
    glEnd();

    // cracks
    glColor3ub(191, 75, 75);
    glLineWidth(40.0f);
    glBegin(GL_LINES);
    glVertex2f(-4.85f, 0.00f);
    glVertex2f(-4.80f, -2.00f);
    glEnd();

    glColor3ub(191, 75, 75);
    glLineWidth(20.0f);
    glBegin(GL_LINES);
    glVertex2f(-10.79f, 0.00f);
    glVertex2f(-10.74f, -2.00f);
    glEnd();

    glColor3ub(191, 75, 75);
    glLineWidth(50.0f);
    glBegin(GL_LINES);
    glVertex2f(-9.33f, 0.00f);
    glVertex2f(-9.31f, -2.00f);
    glEnd();

    glColor3ub(191, 75, 75);
    glLineWidth(50.0f);
    glBegin(GL_LINES);
    glVertex2f(7.71f, 0.00f);
    glVertex2f(7.74f, -2.00f);
    glEnd();

    glColor3ub(191, 75, 75);
    glLineWidth(70.0f);
    glBegin(GL_LINES);
    glVertex2f(10.50f, 0.00f);
    glVertex2f(10.50f, -2.00f);
    glEnd();

    // brown colors
    glColor3ub(129, 38, 38);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(15.93f, -0.48f);
    glVertex2f(16.31f, -0.63f);

    glVertex2f(16.31f, -0.63f);
    glVertex2f(16.32f, -1.13f);

    glVertex2f(16.32f, -1.13f);
    glVertex2f(15.95f, -1.39f);
    glEnd();

    glColor3ub(129, 38, 38);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(16.32f, -1.13f);
    glVertex2f(16.69f, -1.37f);
    glEnd();

    glColor3ub(129, 38, 38);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(6.42f, 0.00f);
    glVertex2f(6.17f, -0.43f);

    glVertex2f(6.17f, -0.43f);
    glVertex2f(6.13f, -1.05f);

    glVertex2f(6.13f, -1.05f);
    glVertex2f(5.27f, -1.20f);

    glVertex2f(5.27f, -1.20f);
    glVertex2f(5.20f, -1.51f);
    glEnd();

    glColor3ub(129, 38, 38);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(6.13f, -1.05f);
    glVertex2f(6.61f, -1.49f);
    glEnd();

    glColor3ub(129, 38, 38);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(1.85f, -0.20f);
    glVertex2f(1.82f, -1.26f);

    glVertex2f(2.43f, -0.80f);
    glVertex2f(2.47f, -1.83f);
    glEnd();

    glColor3ub(129, 38, 38);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(-5.48f, -0.42f);
    glVertex2f(-5.51f, -1.70f);
    glEnd();

    glColor3ub(129, 38, 38);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(-11.96f, -0.34f);
    glVertex2f(-11.87f, -1.69f);
    glEnd();

// drain 1
drawCircle(0.6f, -16.00f, -1.00f, 150, 164, 166);
drawCircle(0.3f, -16.00f, -1.00f, 47, 33, 58);

// drain 2
drawCircle(0.6f, 9.00f, -1.00f, 150, 164, 166);
drawCircle(0.3f, 9.00f, -1.00f, 47, 33, 58);

// drain 3
drawCircle(0.6f, 13.20f, -1.00f, 150, 164, 166);
drawCircle(0.3f, 13.20f, -1.00f, 47, 33, 58);

}
void roadEdges() {
    glColor3ub(93, 110, 117);
    glBegin(GL_POLYGON);
    glVertex2f(-20.00f, 0.20f);
    glVertex2f(-20.00f, 0.00f);
    glVertex2f(20.00f, 0.00f);
    glVertex2f(20.00f, 0.20f);
    glEnd();

    glColor3ub(57, 74, 77);
    glLineWidth(3.0f);

    glBegin(GL_LINES);
    glVertex2f(19.54f, 0.00f);
    glVertex2f(19.57f, 0.20f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(16.93f, 0.07f);
    glVertex2f(17.04f, 0.08f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(14.80f, 0.20f);
    glVertex2f(14.71f, 0.00f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(12.67f, 0.08f);
    glVertex2f(12.84f, 0.11f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(11.97f, 0.06f);
    glVertex2f(12.16f, 0.13f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(11.48f, 0.11f);
    glVertex2f(11.69f, 0.11f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(10.02f, 0.18f);
    glVertex2f(10.00f, 0.00f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(-16.26f, 0.20f);
    glVertex2f(-16.00f, 0.00f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(-14.58f, 0.09f);
    glVertex2f(-14.20f, 0.13f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(-13.44f, 0.20f);
    glVertex2f(-13.60f, 0.00f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(-11.80f, 0.12f);
    glVertex2f(-11.56f, 0.09f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(-11.31f, 0.10f);
    glVertex2f(-11.07f, 0.09f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(-10.40f, 0.20f);
    glVertex2f(-10.25f, 0.00f);
    glEnd();
}

void mainRoad() {
    glColor3ub(60, 60, 60); // Road color
    glBegin(GL_POLYGON);
    glVertex2f(-20.00f, 2.72f);
    glVertex2f(-20.00f, 0.20f);
    glVertex2f(20.00f, 0.20f);
    glVertex2f(20.00f, 2.72f);
    glEnd();

    // road stripes
    glLineWidth(3.0f);
    glColor3ub(88, 93, 96); // Stripe color
    glBegin(GL_LINES);

    glVertex2f(-20.0f, 1.30f); glVertex2f(-18.0f, 1.30f);
    glVertex2f(-16.0f, 1.30f); glVertex2f(-14.0f, 1.30f);
    glVertex2f(-12.0f, 1.30f); glVertex2f(-10.0f, 1.30f);
    glVertex2f(-8.0f, 1.30f);  glVertex2f(-6.0f, 1.30f);
    glVertex2f(-4.0f, 1.30f);  glVertex2f(-2.0f, 1.30f);
    glVertex2f(0.0f, 1.30f);   glVertex2f(2.0f, 1.30f);
    glVertex2f(4.0f, 1.30f);   glVertex2f(6.0f, 1.30f);
    glVertex2f(8.0f, 1.30f);   glVertex2f(10.0f, 1.30f);
    glVertex2f(12.0f, 1.30f);  glVertex2f(14.0f, 1.30f);
    glVertex2f(16.0f, 1.30f);  glVertex2f(18.0f, 1.30f);

    glEnd();
}
void sideFactory1() {
    // front wall
    glColor3ub(48, 63, 70);
    glBegin(GL_POLYGON);
    glVertex2f(-12.90f, 6.85f);
    glVertex2f(-12.90f, 2.72f);
    glVertex2f(-10.00f, 2.72f);
    glVertex2f(-10.00f, 5.45f);
    glEnd();

    // shadow
    glColor3ub(32, 45, 51);
    glBegin(GL_POLYGON);
    glVertex2f(-13.00f, 6.90f);
    glVertex2f(-13.00f, 2.72f);
    glVertex2f(-12.90f, 2.72f);
    glVertex2f(-12.90f, 6.85f);
    glEnd();

    // roof
    glColor3ub(101, 9, 6);
    glBegin(GL_POLYGON);
    glVertex2f(-13.00f, 7.20f);
    glVertex2f(-13.00f, 6.90f);
    glVertex2f(-12.90f, 6.85f);
    glVertex2f(-10.00f, 5.40f);
    glVertex2f(-10.00f, 5.70f);
    glEnd();

    // glass
    glColor3ub(165, 216, 222);
    glBegin(GL_POLYGON);
    glVertex2f(-12.50f, 5.00f);
    glVertex2f(-12.50f, 2.72f);
    glVertex2f(-11.50f, 2.72f);
    glVertex2f(-11.50f, 5.00f);
    glEnd();

    // border
    glColor3ub(0, 0, 0);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(-12.50f, 4.50f); glVertex2f(-11.50f, 4.50f);
    glVertex2f(-12.50f, 4.00f); glVertex2f(-11.50f, 4.00f);
    glVertex2f(-12.50f, 3.50f); glVertex2f(-11.50f, 3.50f);
    glVertex2f(-12.50f, 3.00f); glVertex2f(-11.50f, 3.00f);
    glEnd();
}

void sideFactory2() {
    // front wall
    glColor3ub(72,92,101);
    glBegin(GL_POLYGON);
    glVertex2f(-15.90f, 6.85f);
    glVertex2f(-15.90f, 2.72f);
    glVertex2f(-13.00f, 2.72f);
    glVertex2f(-13.00f, 5.45f);
    glEnd();

    // shadow
    glColor3ub(32, 45, 51);
    glBegin(GL_POLYGON);
    glVertex2f(-16.00f, 6.90f);
    glVertex2f(-16.00f, 2.72f);
    glVertex2f(-15.90f, 2.72f);
    glVertex2f(-15.90f, 6.85f);
    glEnd();

    // roof
    glColor3ub(101, 9, 6);
    glBegin(GL_POLYGON);
    glVertex2f(-16.00f, 7.20f);
    glVertex2f(-16.00f, 6.90f);
    glVertex2f(-15.90f, 6.85f);
    glVertex2f(-13.00f, 5.45f);
    glVertex2f(-13.00f, 5.75f);
    glEnd();

        // glass
    glColor3ub(165, 216, 222);
    glBegin(GL_POLYGON);
    glVertex2f(-15.50f, 5.00f);
    glVertex2f(-15.50f, 2.72f);
    glVertex2f(-14.49f, 2.72f);
    glVertex2f(-14.50f, 5.00f);
    glEnd();

        // border
    glColor3ub(0, 0, 0);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(-15.50f, 4.50f); glVertex2f(-14.50f, 4.50f);
    glVertex2f(-15.50f, 4.00f); glVertex2f(-14.50f, 4.00f);
    glVertex2f(-15.50f, 3.50f); glVertex2f(-14.50f, 3.50f);
    glVertex2f(-15.50f, 3.00f); glVertex2f(-14.50f, 3.00f);

    glEnd();

}

void sideFactory3() {
    // front wall
    glColor3ub(96,120,132);
    glBegin(GL_POLYGON);
    glVertex2f(-17.90f, 6.83f);
    glVertex2f(-17.90f, 2.72f);
    glVertex2f(-16.00f, 2.72f);
    glVertex2f(-16.00f, 5.45f);
    glEnd();

    // shadow
    glColor3ub(32, 45, 51);
    glBegin(GL_POLYGON);
    glVertex2f(-18.00f, 6.90f);
    glVertex2f(-18.00f, 2.72f);
    glVertex2f(-17.90f, 2.72f);
    glVertex2f(-17.90f, 6.83f);
    glEnd();

    // roof
    glColor3ub(101, 9, 6);
    glBegin(GL_POLYGON);
    glVertex2f(-18.00f, 7.20f);
    glVertex2f(-18.00f, 6.90f);
    glVertex2f(-16.00f, 5.45f);
    glVertex2f(-16.00f, 5.75f);
    glEnd();

    // glass
    glColor3ub(165, 216, 222);
    glBegin(GL_POLYGON);
    glVertex2f(-17.50f, 5.00f);
    glVertex2f(-17.50f, 2.72f);
    glVertex2f(-16.50f, 2.72f);
    glVertex2f(-16.50f, 5.00f);
    glEnd();
     // border
    glColor3ub(0, 0, 0);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(-17.50f, 4.50f); glVertex2f(-16.50f, 4.50f);
    glVertex2f(-17.50f, 4.00f); glVertex2f(-16.50f, 4.00f);
    glVertex2f(-17.50f, 3.50f); glVertex2f(-16.50f, 3.50f);
    glVertex2f(-17.50f, 3.00f); glVertex2f(-16.50f, 3.00f);
    glEnd();


}

void sideFactory4() {
    // front wall
    glColor3ub(48, 63, 70);
    glBegin(GL_POLYGON);
    glVertex2f(-20.00f, 6.50f);
    glVertex2f(-20.00f, 2.72f);
    glVertex2f(-18.00f, 2.72f);
    glVertex2f(-18.00f, 5.40f);
    glEnd();

    // roof
    glColor3ub(101, 9, 6);
    glBegin(GL_POLYGON);
    glVertex2f(-20.00f, 6.80f);
    glVertex2f(-20.00f, 6.50f);
    glVertex2f(-18.00f, 5.40f);
    glVertex2f(-18.00f, 5.70f);
    glEnd();

    // glass
    glColor3ub(165, 216, 222);
    glBegin(GL_POLYGON);
    glVertex2f(-20.00f, 5.00f);
    glVertex2f(-20.00f, 2.72f);
    glVertex2f(-19.50f, 2.72f);
    glVertex2f(-19.50f, 5.00f);
    glEnd();

    // border
    glColor3ub(0, 0, 0);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(-20.00f, 4.50f); glVertex2f(-19.50f, 4.50f);
    glVertex2f(-20.00f, 4.00f); glVertex2f(-19.50f, 4.00f);
    glVertex2f(-20.00f, 3.50f); glVertex2f(-19.50f, 3.50f);
    glVertex2f(-20.00f, 3.00f); glVertex2f(-19.50f, 3.00f);
    glEnd();
}

void cargo_ship() {
        glPushMatrix();
    glTranslatef(cargo_ship_move, 0.0f, 0.0f);
    glColor3ub(67, 52, 71);
    glBegin(GL_POLYGON);
    glVertex2f(0.40f, -4.40f);
    glVertex2f(0.60f, -5.00f);
    glVertex2f(1.50f, -6.00f);
    glVertex2f(18.80f, -6.00f);
    glVertex2f(19.60f, -5.00f);
    glVertex2f(19.67f, -4.76f);
    glVertex2f(19.69f, -4.40f);
    glEnd();

    // cargo 1
    glColor3ub(255, 0, 0); // Red
    glBegin(GL_POLYGON);
    glVertex2f(2.80f, -3.60f);
    glVertex2f(2.80f, -4.40f);
    glVertex2f(3.60f, -4.40f);
    glVertex2f(3.60f, -3.60f);
    glEnd();

    // cargo 2
    glColor3ub(0, 255, 0); // Green
    glBegin(GL_POLYGON);
    glVertex2f(3.60f, -3.60f);
    glVertex2f(3.60f, -4.40f);
    glVertex2f(6.00f, -4.40f);
    glVertex2f(6.00f, -3.60f);
    glEnd();

    // cargo 3
    glColor3ub(0, 0, 255); // Blue
    glBegin(GL_POLYGON);
    glVertex2f(6.00f, -3.60f);
    glVertex2f(6.00f, -4.40f);
    glVertex2f(7.60f, -4.40f);
    glVertex2f(7.60f, -3.60f);
    glEnd();

    // cargo 4
    glColor3ub(255, 255, 0); // Yellow
    glBegin(GL_POLYGON);
    glVertex2f(7.60f, -3.60f);
    glVertex2f(7.60f, -4.40f);
    glVertex2f(8.00f, -4.40f);
    glVertex2f(8.00f, -3.60f);
    glEnd();

    // cargo 5
    glColor3ub(255, 165, 0); // Orange
    glBegin(GL_POLYGON);
    glVertex2f(8.00f, -3.60f);
    glVertex2f(8.00f, -4.40f);
    glVertex2f(13.30f, -4.40f);
    glVertex2f(13.30f, -3.60f);
    glEnd();

    // upside cargo 1
    glColor3ub(0, 127, 255); // Bright Blue
    glBegin(GL_POLYGON);
    glVertex2f(6.20f, -2.40f);
    glVertex2f(6.20f, -3.60f);
    glVertex2f(6.80f, -3.60f);
    glVertex2f(6.80f, -2.40f);
    glEnd();
    // shadow 1
    glColor3ub(70, 70, 70); // Gray shadow
    glBegin(GL_POLYGON);
    glVertex2f(6.80f, -2.40f);
    glVertex2f(6.80f, -3.60f);
    glVertex2f(7.00f, -3.60f);
    glVertex2f(7.00f, -2.40f);
    glEnd();

    // upside cargo 2
    glColor3ub(56, 142, 60); // Green
    glBegin(GL_POLYGON);
    glVertex2f(7.00f, -2.40f);
    glVertex2f(7.00f, -3.60f);
    glVertex2f(7.50f, -3.60f);
    glVertex2f(7.50f, -2.40f);
    glEnd();
    // shadow 2
    glColor3ub(191, 255, 0); // Yellow-Green shadow
    glBegin(GL_POLYGON);
    glVertex2f(7.50f, -2.40f);
    glVertex2f(7.50f, -3.60f);
    glVertex2f(9.20f, -3.60f);
    glVertex2f(9.20f, -2.40f);
    glEnd();

    // upside cargo 3
    glColor3ub(231, 90, 35); // Orange-Red
    glBegin(GL_POLYGON);
    glVertex2f(9.20f, -2.40f);
    glVertex2f(9.20f, -3.60f);
    glVertex2f(9.30f, -3.60f);
    glVertex2f(9.30f, -2.40f);
    glEnd();
    // shadow 3
    glColor3ub(65, 58, 12); // Dark Brown shadow
    glBegin(GL_POLYGON);
    glVertex2f(9.30f, -2.40f);
    glVertex2f(9.30f, -3.60f);
    glVertex2f(11.00f, -3.60f);
    glVertex2f(11.00f, -2.40f);
    glEnd();

    // captain_cabin front
    glColor3ub(221, 198, 186);
    glBegin(GL_POLYGON);
    glVertex2f(12.40f, -1.40f);
    glVertex2f(11.63f, -4.40f);
    glVertex2f(14.69f, -4.40f);
    glVertex2f(14.40f, -1.40f);
    glEnd();

    // captain_cabin back
    glColor3ub(153, 123, 128);
    glBegin(GL_POLYGON);
    glVertex2f(14.40f, -1.40f);
    glVertex2f(14.69f, -4.40f);
    glVertex2f(18.99f, -4.40f);
    glVertex2f(18.47f, -3.13f);
    glVertex2f(16.90f, -3.13f);
    glVertex2f(16.20f, -1.50f);
    glEnd();

    // front glass
    glColor3ub(180, 220, 255); // Light blue glass
    glBegin(GL_POLYGON);
    glVertex2f(12.20f, -2.16f);
    glVertex2f(12.18f, -2.25f);
    glVertex2f(14.48f, -2.25f);
    glVertex2f(14.47f, -2.16f);
    glEnd();

    // back glass
    glColor3ub(120, 180, 210); // Slightly darker blue for back glass
    glBegin(GL_POLYGON);
    glVertex2f(14.47f, -2.16f);
    glVertex2f(14.48f, -2.25f);
    glVertex2f(16.56f, -2.33f);
    glVertex2f(16.52f, -2.24f);
    glEnd();
    glPopMatrix();
}

void c1() {
    drawCircle(1.10f, -8.90f, 6.40f, 80, 50, 73); // Circle

    // BODY
    glColor3ub(165, 184, 184);
    glBegin(GL_POLYGON);
    glVertex2f(-10.00f, 6.20f);
    glVertex2f(-10.00f, 2.72f);
    glVertex2f(-7.80f, 2.72f);
    glVertex2f(-7.80f, 6.20f);
    glEnd();

    // edge
    glColor3ub(111, 134, 148);
    glBegin(GL_POLYGON);
    glVertex2f(-10.00f, 6.40f);
    glVertex2f(-10.00f, 6.20f);
    glVertex2f(-7.80f, 6.20f);
    glVertex2f(-7.80f, 6.40f);
    glEnd();
}

void c2() {
    drawCircle(1.20f, -6.60f, 7.25f, 80, 50, 73); // Circle

    // BODY
glColor3ub(40, 40, 60);
    glBegin(GL_POLYGON);
    glVertex2f(-7.80f, 7.00f);
    glVertex2f(-7.80f, 2.72f);
    glVertex2f(-5.40f, 2.72f);
    glVertex2f(-5.40f, 7.00f);
    glEnd();

    // edge
    glColor3ub(111, 134, 148);
    glBegin(GL_POLYGON);
    glVertex2f(-7.80f, 7.25f);
    glVertex2f(-7.80f, 7.00f);
    glVertex2f(-5.40f, 7.00f);
    glVertex2f(-5.40f, 7.25f);
    glEnd();
}

void c3() {

        //pipe
    glColor3ub(150, 160, 170);
    glBegin(GL_POLYGON);
    glVertex2f(-5.70f, 6.40f);
    glVertex2f(-5.70f, 5.80f);
    glVertex2f(-5.50f, 5.80f);
    glVertex2f(-5.50f, 6.20f);
    glVertex2f(-4.00f, 6.20f);
    glVertex2f(-4.00f, 6.40f);
    glEnd();

    drawCircle(0.85f, -5.65f, 5.18f, 236,53,53); // Circle

    // BODY: dark grey-blue shade
    glColor3ub(239,243,246);
    glBegin(GL_POLYGON);
    glVertex2f(-6.50f, 5.18f);
    glVertex2f(-6.50f, 2.72f);
    glVertex2f(-4.80f, 2.72f);
    glVertex2f(-4.80f, 5.18f);
    glEnd();

    // edge
    glColor3ub(111, 134, 148);
    glBegin(GL_POLYGON);
    glVertex2f(-6.50f, 5.18f);
    glVertex2f(-6.50f, 5.00f);
    glVertex2f(-4.80f, 5.00f);
    glVertex2f(-4.80f, 5.18f);
    glEnd();


}

void c4() {
    // edge
    glColor3ub(166, 15, 14);
    glBegin(GL_POLYGON);
    glVertex2f(-6.40f, 9.30f);
    glVertex2f(-6.40f, 9.00f);
    glVertex2f(-4.40f, 9.00f);
    glVertex2f(-4.40f, 9.00f);
    glVertex2f(-4.40f, 9.30f);
    glEnd();

    // body
    glColor3ub(246, 93, 77);
    glBegin(GL_POLYGON);
    glVertex2f(-6.20f, 9.00f);
    glVertex2f(-6.40f, 7.25f);
    glVertex2f(-5.40f, 2.72f);
    glVertex2f(-3.87f, 2.72f);
    glVertex2f(-4.60f, 9.00f);
    glEnd();
}

void c5() {
    // edge
    glColor3ub(151, 173, 173);
    glBegin(GL_POLYGON);
        glVertex2f(-4.10f, 7.70f);
        glVertex2f(-4.00f, 7.60f);
        glVertex2f(-1.80f, 7.60f);
        glVertex2f(-1.70f, 7.70f);
    glEnd();

    // body
    glColor3ub(90,89,99);
    glBegin(GL_POLYGON);
        glVertex2f(-4.00f, 7.60f);
        glVertex2f(-4.00f, 6.00f);
        glVertex2f(-4.20f, 5.40f);
        glVertex2f(-5.07f, 2.72f);
        glVertex2f(-1.50f, 2.72f);
        glVertex2f(-1.50f, 5.20f);
        glVertex2f(-1.60f, 5.40f);
        glVertex2f(-1.80f, 6.00f);
        glVertex2f(-1.80f, 7.60f);
    glEnd();

    // stripe
    glColor3ub(250, 52, 51);
    glBegin(GL_POLYGON);
        glVertex2f(-4.00f, 6.00f);
        glVertex2f(-4.20f, 5.40f);
        glVertex2f(-1.60f, 5.40f);
        glVertex2f(-1.80f, 6.00f);
    glEnd();
}

void house() {
    // Back side - front wall
    glColor3ub(200, 180, 140); // example color
    glBegin(GL_POLYGON);
    glVertex2f(-1.50f, 5.20f);
    glVertex2f(-1.50f, 2.72f);
    glVertex2f(-0.40f, 2.72f);
    glVertex2f(-0.40f, 5.20f);
    glEnd();

    // Edge of back wall
    glColor3ub(120, 100, 80); // darker edge
    glBegin(GL_POLYGON);
    glVertex2f(-1.50f, 5.20f);
    glVertex2f(-1.50f, 5.10f);
    glVertex2f(-0.40f, 5.10f);
    glVertex2f(-0.40f, 5.20f);
    glEnd();

    // Front side - wall
    glColor3ub(220, 200, 160); // lighter wall
    glBegin(GL_POLYGON);
    glVertex2f(-0.40f, 5.10f);
    glVertex2f(-0.40f, 2.72f);
    glVertex2f(0.90f, 2.72f);
    glVertex2f(0.90f, 5.13f);
    glEnd();

    // Edge of front wall
    glColor3ub(140, 120, 90); // another edge shade
    glBegin(GL_POLYGON);
    glVertex2f(-0.40f, 5.20f);
    glVertex2f(-0.40f, 5.10f);
    glVertex2f(0.90f, 5.13f);
    glVertex2f(0.96f, 5.13f);
    glVertex2f(0.96f, 5.23f);
    glVertex2f(0.83f, 5.23f);
    glEnd();

    // WINDOWS (light blue)
    glColor3ub(170, 220, 255);

    // Row 1
    glBegin(GL_POLYGON);
    glVertex2f(-0.30f, 4.90f); glVertex2f(-0.30f, 4.60f); glVertex2f(-0.10f, 4.60f); glVertex2f(-0.10f, 4.90f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.10f, 4.90f); glVertex2f(0.10f, 4.60f); glVertex2f(0.30f, 4.60f); glVertex2f(0.30f, 4.90f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.50f, 4.90f); glVertex2f(0.50f, 4.60f); glVertex2f(0.70f, 4.60f); glVertex2f(0.70f, 4.90f);
    glEnd();

    // Row 2
    glBegin(GL_POLYGON);
    glVertex2f(-0.30f, 4.50f); glVertex2f(-0.30f, 4.20f); glVertex2f(-0.10f, 4.20f); glVertex2f(-0.10f, 4.50f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.10f, 4.50f); glVertex2f(0.10f, 4.20f); glVertex2f(0.30f, 4.20f); glVertex2f(0.30f, 4.50f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.50f, 4.50f); glVertex2f(0.50f, 4.20f); glVertex2f(0.70f, 4.20f); glVertex2f(0.70f, 4.50f);
    glEnd();

    // Row 3
    glBegin(GL_POLYGON);
    glVertex2f(-0.30f, 4.10f); glVertex2f(-0.30f, 3.80f); glVertex2f(-0.10f, 3.80f); glVertex2f(-0.10f, 4.10f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.10f, 4.10f); glVertex2f(0.10f, 3.80f); glVertex2f(0.30f, 3.80f); glVertex2f(0.30f, 4.10f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.50f, 4.10f); glVertex2f(0.50f, 3.80f); glVertex2f(0.70f, 3.80f); glVertex2f(0.70f, 4.10f);
    glEnd();

    // Row 4
    glBegin(GL_POLYGON);
    glVertex2f(-0.30f, 3.70f); glVertex2f(-0.30f, 3.40f); glVertex2f(-0.10f, 3.40f); glVertex2f(-0.10f, 3.70f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.10f, 3.70f); glVertex2f(0.10f, 3.40f); glVertex2f(0.30f, 3.40f); glVertex2f(0.30f, 3.70f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.50f, 3.70f); glVertex2f(0.50f, 3.40f); glVertex2f(0.70f, 3.40f); glVertex2f(0.70f, 3.70f);
    glEnd();

    // Row 5
    glBegin(GL_POLYGON);
    glVertex2f(-0.30f, 3.30f); glVertex2f(-0.30f, 3.00f); glVertex2f(-0.10f, 3.00f); glVertex2f(-0.10f, 3.30f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.10f, 3.30f); glVertex2f(0.10f, 3.00f); glVertex2f(0.30f, 3.00f); glVertex2f(0.30f, 3.30f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.50f, 3.30f); glVertex2f(0.50f, 3.00f); glVertex2f(0.70f, 3.00f); glVertex2f(0.70f, 3.30f);
    glEnd();
}

void c6() {
    glColor3ub(165, 181, 180);
    glBegin(GL_POLYGON);
    glVertex2f(1.00f, 8.50f);
    glVertex2f(1.00f, 7.00f);
    glVertex2f(0.83f, 5.56f);
    glVertex2f(-0.41f, 2.72f);
    glVertex2f(4.48f, 2.72f);
    glVertex2f(3.50f, 5.60f);
    glVertex2f(3.33f, 7.00f);
    glVertex2f(3.30f, 8.50f);
    glEnd();
}

void c7() {
    glColor3ub(235, 239, 242);
    glBegin(GL_POLYGON);
    glVertex2f(3.60f, 8.00f);
    glVertex2f(3.60f, 6.00f);
    glVertex2f(3.20f, 4.40f);
    glVertex2f(2.47f, 2.72f);
    glVertex2f(7.14f, 2.72f);
    glVertex2f(6.40f, 4.40f);
    glVertex2f(6.00f, 6.00f);
    glVertex2f(6.00f, 8.00f);
    glEnd();
}

void c8() {
    glColor3ub(254,254,254); // Example light grey shade, adjust as needed
    glBegin(GL_POLYGON);
    glVertex2f(6.70f, 11.10f);
    glVertex2f(6.60f, 8.00f);
    glVertex2f(6.50f, 6.50f);
    glVertex2f(6.40f, 4.40f);
    glVertex2f(6.00f, 2.72f);
    glVertex2f(8.60f, 2.72f);
    glVertex2f(8.20f, 4.40f);
    glVertex2f(8.10f, 6.50f);
    glVertex2f(8.00f, 8.00f);
    glVertex2f(7.90f, 11.10f);
    glEnd();
}

void c9() {
    glColor3ub(104, 134, 132);
    glBegin(GL_POLYGON);
    glVertex2f(8.40f, 13.00f);
    glVertex2f(8.40f, 6.50f);
    glVertex2f(8.10f, 2.72f);
    glVertex2f(9.50f, 2.72f);
    glVertex2f(9.20f, 6.50f);
    glVertex2f(9.20f, 13.00f);
    glEnd();
}

void powerstation() {
    // Body - left section
    glColor3ub(144, 191, 189);
    glBegin(GL_POLYGON);
    glVertex2f(10.40f, 6.30f);
    glVertex2f(10.40f, 2.72f);
    glVertex2f(14.00f, 2.72f);
    glVertex2f(14.00f, 6.30f);
    glEnd();

    // Body - right section
    glColor3ub(74, 137, 134);
    glBegin(GL_POLYGON);
    glVertex2f(14.00f, 6.30f);
    glVertex2f(14.00f, 2.72f);
    glVertex2f(15.80f, 2.72f);
    glVertex2f(15.80f, 6.30f);
    glEnd();

    // Edge - left section
    glColor3ub(88, 83, 118);
    glBegin(GL_POLYGON);
    glVertex2f(10.40f, 6.30f);
    glVertex2f(10.40f, 6.20f);
    glVertex2f(14.00f, 6.20f);
    glVertex2f(14.00f, 6.30f);
    glEnd();

    // Edge - right section
    glColor3ub(45, 41, 72);
    glBegin(GL_POLYGON);
    glVertex2f(14.00f, 6.30f);
    glVertex2f(14.00f, 6.20f);
    glVertex2f(15.80f, 6.20f);
    glVertex2f(15.80f, 6.30f);
    glEnd();

    // Top edge bar
    glColor3ub(45, 41, 72);
    glBegin(GL_POLYGON);
    glVertex2f(10.80f, 6.45f);
    glVertex2f(10.80f, 6.30f);
    glVertex2f(15.30f, 6.30f);
    glVertex2f(15.30f, 6.45f);
    glEnd();

    // Small black rectangle
    glColor3ub(0, 0, 0);
    glBegin(GL_POLYGON);
    glVertex2f(12.00f, 6.60f);
    glVertex2f(12.00f, 6.45f);
    glVertex2f(12.90f, 6.45f);
    glVertex2f(12.90f, 6.60f);
    glEnd();
}

void c10() {
    // Draw circle background
    drawCircle(0.65f, 16.45f, 6.00f, 59, 35, 56);

    // Main body
    glColor3ub(180, 180, 190); // Example color, change as needed
    glBegin(GL_POLYGON);
    glVertex2f(15.80f, 6.00f);
    glVertex2f(15.80f, 2.72f);
    glVertex2f(17.10f, 2.72f);
    glVertex2f(17.10f, 6.00f);
    glEnd();

    // Edges
    glColor3ub(120, 110, 140); // Example edge color
    glBegin(GL_POLYGON);
    glVertex2f(15.80f, 6.00f);
    glVertex2f(15.80f, 5.80f);
    glVertex2f(17.10f, 5.80f);
    glVertex2f(17.10f, 6.00f);
    glEnd();
}

void c11() {
    // Draw circle background
    drawCircle(1.01f, 18.01f, 6.44f, 59, 35, 56);

    // Main body
    glColor3ub(200, 200, 210); // Example color, change as needed
    glBegin(GL_POLYGON);
    glVertex2f(17.00f, 6.44f);
    glVertex2f(17.00f, 2.72f);
    glVertex2f(19.02f, 2.72f);
    glVertex2f(19.02f, 6.44f);
    glVertex2f(17.10f, 6.00f);
    glEnd();

    // Edges
    glColor3ub(130, 120, 150); // Example edge color
    glBegin(GL_POLYGON);
    glVertex2f(17.00f, 6.44f);
    glVertex2f(17.00f, 6.30f);
    glVertex2f(19.02f, 6.30f);
    glVertex2f(19.02f, 6.44f);
    glEnd();
}

void oilShip() {
    glPushMatrix();
    glTranslatef(oil_ship_move, 0.0f, 0.0f);
        // Lower section (red)
    glColor3ub(255, 0, 0);
    glBegin(GL_POLYGON);
    glVertex2f(-17.60f, -1.20f);
    glVertex2f(-17.60f, -2.50f);
    glVertex2f(-13.50f, -2.50f);
    glVertex2f(-13.50f, -1.20f);
    glEnd();

    // Upper section (light grey)
    glColor3ub(213, 207, 207);
    glBegin(GL_POLYGON);
    glVertex2f(-16.40f, 0.40f);
    glVertex2f(-16.40f, -1.20f);
    glVertex2f(-13.50f, -1.20f);
    glVertex2f(-13.50f, -0.20f);
    glVertex2f(-13.79f, -0.20f);
    glVertex2f(-13.80f, 0.40f);
    glEnd();

// Backside chimney
glColor3ub(80, 80, 80);
glBegin(GL_POLYGON);
glVertex2f(-17.40f, 1.60f);
glVertex2f(-17.20f, 1.40f);
glVertex2f(-17.60f, -1.20f);
glVertex2f(-16.40f, -1.20f);
glVertex2f(-16.40f, 1.60f);
glEnd();
      // Main body (black)
glColor3ub(0, 0, 0);
glBegin(GL_POLYGON);
glVertex2f(-19.00f, -2.50f);
glVertex2f(-19.00f, -4.00f);
glVertex2f(-18.50f, -4.00f);
glVertex2f(-18.00f, -4.50f);
glVertex2f(-17.50f, -5.00f);
glVertex2f(-17.00f, -5.00f);
glVertex2f(4.00f, -5.00f);
glVertex2f(3.50f, -4.00f);
glVertex2f(4.00f, -3.50f);
glVertex2f(5.50f, -2.50f);
glVertex2f(6.50f, -1.20f);
glVertex2f(3.00f, -1.20f);
glVertex2f(2.00f, -1.20f);
glVertex2f(-12.80f, -1.20f);
glVertex2f(-13.00f, -2.50f);
glVertex2f(-19.00f, -2.50f);
glEnd();
    glPopMatrix();
}

void soil_land() {
    glColor3ub(167,86,56); // Soil brown
    glBegin(GL_POLYGON);
        glVertex2f(-10.14f, -6.63f);
        glVertex2f(-10.08f, -7.04f);
        glVertex2f(-12.83f, -7.31f);
        glVertex2f(-11.25f, -7.68f);
        glVertex2f(-14.64f, -8.02f);
        glVertex2f(-14.27f, -8.48f);
        glVertex2f(-13.33f, -8.57f);
        glVertex2f(-12.99f, -8.78f);
        glVertex2f(-13.88f, -9.15f);
        glVertex2f(-16.68f, -9.33f);
        glVertex2f(-17.50f, -9.70f);
        glVertex2f(-17.04f, -10.00f);
        glVertex2f(12.41f, -10.00f);
        glVertex2f(13.56f, -9.64f);
        glVertex2f(6.23f, -8.91f);
        glVertex2f(10.56f, -7.96f);
        glVertex2f(7.46f, -7.74f);
        glVertex2f(9.55f, -7.42f);
        glVertex2f(6.00f, -7.00f);
        glVertex2f(6.93f, -6.44f);
        glVertex2f(4.95f, -6.63f);
        glVertex2f(1.74f, -6.82f);
        glVertex2f(-2.03f, -6.30f);
        glVertex2f(-2.79f, -6.25f);
        glVertex2f(-6.46f, -6.77f);
    glEnd();
}
void soil_layer() {
    glColor3ub(192, 96, 72); // Soil layer color
    glBegin(GL_POLYGON);
        glVertex2f(-3.03f, -7.19f);
        glVertex2f(-4.83f, -7.67f);
        glVertex2f(-9.34f, -8.33f);
        glVertex2f(-11.69f, -8.78f);
        glVertex2f(-10.59f, -9.14f);
        glVertex2f(-12.15f, -9.35f);
        glVertex2f(-12.39f, -9.34f);
        glVertex2f(-13.64f, -9.65f);
        glVertex2f(-12.35f, -10.00f);
        glVertex2f(-5.37f, -10.00f);
        glVertex2f(4.53f, -9.61f);
        glVertex2f(2.90f, -9.50f);
        glVertex2f(1.50f, -9.43f);
        glVertex2f(1.78f, -9.18f);
        glVertex2f(3.80f, -8.98f);
        glVertex2f(5.15f, -8.76f);
        glVertex2f(5.31f, -8.37f);
        glVertex2f(4.00f, -8.00f);
        glVertex2f(-2.29f, -7.75f);
        glVertex2f(-1.54f, -7.41f);
        glVertex2f(-1.50f, -7.16f);
    glEnd();
}
void cutted_tree() {
    glColor3ub(160, 68, 29); // Tree body color (brown)
    glBegin(GL_POLYGON);
        glVertex2f(13.76f, -6.00f);
        glVertex2f(13.62f, -6.21f);
        glVertex2f(13.68f, -6.49f);
        glVertex2f(13.48f, -6.89f);
        glVertex2f(12.80f, -7.30f);
        glVertex2f(12.17f, -7.49f);
        glVertex2f(13.05f, -7.46f);
        glVertex2f(11.88f, -7.81f);
        glVertex2f(13.39f, -7.74f);
        glVertex2f(14.06f, -7.97f);
        glVertex2f(14.57f, -7.76f);
        glVertex2f(14.75f, -7.99f);
        glVertex2f(15.50f, -8.00f);
        glVertex2f(16.14f, -7.80f);
        glVertex2f(16.63f, -7.87f);
        glVertex2f(17.23f, -7.71f);
        glVertex2f(17.72f, -7.78f);
        glVertex2f(17.39f, -7.49f);
        glVertex2f(17.25f, -7.43f);
        glVertex2f(16.50f, -7.00f);
        glVertex2f(16.09f, -6.43f);
        glVertex2f(16.00f, -6.00f);
        glVertex2f(16.14f, -5.44f);
        glVertex2f(15.99f, -5.61f);
        glVertex2f(15.55f, -5.76f);
        glVertex2f(14.97f, -5.78f);
        glVertex2f(14.39f, -5.72f);

        //ipper part
        glBegin(GL_POLYGON);
        glColor3ub(232,155,117);
        glVertex2f(14.84f, -5.08f);
        glVertex2f(14.30f, -5.16f);
        glVertex2f(13.85f, -5.37f);
        glVertex2f(14.39f, -5.72f);
        glVertex2f(14.97f, -5.78f);
        glVertex2f(15.55f, -5.76f);
        glVertex2f(15.99f, -5.61f);
        glVertex2f(16.14f, -5.44f);
        glVertex2f(16.04f, -5.32f);
        glVertex2f(15.76f, -5.17f);
        glVertex2f(15.34f, -5.08f);
    glEnd();
}

void small_building() {
    // back side
    glColor3ub(162, 179, 177);
    glBegin(GL_POLYGON);
        glVertex2f(-1.80f, 7.12f);
        glVertex2f(-1.80f, 6.00f);
        glVertex2f(-1.60f, 5.40f);
        glVertex2f(-1.50f, 5.20f);
        glVertex2f(-0.80f, 5.20f);
        glVertex2f(-0.80f, 7.12f);
    glEnd();

    // front side
    glColor3ub(101, 103, 106);
    glBegin(GL_POLYGON);
        glVertex2f(-0.80f, 7.12f);
        glVertex2f(-0.80f, 5.20f);
        glVertex2f(0.83f, 5.23f);
        glVertex2f(0.83f, 7.15f);
    glEnd();

    // window 1
    glColor3ub(63, 189, 186);
    glBegin(GL_POLYGON);
        glVertex2f(-0.60f, 6.80f);
        glVertex2f(-0.60f, 6.20f);
        glVertex2f(-0.20f, 6.20f);
        glVertex2f(-0.20f, 6.80f);
    glEnd();

    // window 2
    glColor3ub(63, 189, 186);
    glBegin(GL_POLYGON);
        glVertex2f(0.20f, 6.80f);
        glVertex2f(0.20f, 6.20f);
        glVertex2f(0.60f, 6.20f);
        glVertex2f(0.60f, 6.80f);
    glEnd();
}

void mobile_tower1() {
    // Draw upper side (as a quad)
    glColor3ub(64, 60, 96); // Tower top color
    glBegin(GL_QUADS);
        glVertex2f(9.70f, 10.20f);
        glVertex2f(9.65f, 9.70f);
        glVertex2f(10.30f, 9.70f);
        glVertex2f(10.25f, 10.20f);
    glEnd();

    // Set line width for the lines
    glLineWidth(2.0f);

    // Draw lines
    glBegin(GL_LINES);
    //border
   glVertex2f(9.45f, 9.7f); glVertex2f(9.45f, 2.72f);
        // Main vertical and zig-zag structure
        glVertex2f(10.54f, 2.72f); glVertex2f(10.50f, 9.70f);
        glVertex2f(10.50f, 9.70f); glVertex2f(9.45f, 9.70f);
        glVertex2f(9.45f, 9.70f); glVertex2f(10.49f, 8.80f);
        glVertex2f(10.49f, 8.80f); glVertex2f(9.43f, 7.96f);
        glVertex2f(9.43f, 7.96f); glVertex2f(10.52f, 6.96f);
        glVertex2f(10.52f, 6.96f); glVertex2f(9.40f, 6.29f);
        glVertex2f(9.40f, 6.29f); glVertex2f(10.53f, 5.38f);
        glVertex2f(10.53f, 5.38f); glVertex2f(9.37f, 3.91f);
        glVertex2f(9.37f, 3.91f); glVertex2f(10.54f, 3.51f);

        // Additional left-right cross bracing
        glVertex2f(10.50f, 9.70f); glVertex2f(9.44f, 8.82f);
        glVertex2f(9.44f, 8.82f); glVertex2f(10.51f, 8.02f);
        glVertex2f(10.51f, 8.02f); glVertex2f(9.42f, 7.15f);
        glVertex2f(9.42f, 7.15f); glVertex2f(10.52f, 6.29f);
        glVertex2f(10.52f, 6.29f); glVertex2f(9.39f, 5.38f);
        glVertex2f(9.39f, 5.38f); glVertex2f(10.53f, 4.43f);
        glVertex2f(10.53f, 4.43f); glVertex2f(9.37f, 3.15f);
    glEnd();

    // Reset line width for future drawing

}


void mobile_tower2() {
    // Draw upper side (as a quad)
    glColor3ub(64, 60, 96); // Same color as previous tower top
    glBegin(GL_QUADS);
        glVertex2f(11.30f, 9.80f);
        glVertex2f(11.30f, 9.20f);
        glVertex2f(11.90f, 9.20f);
        glVertex2f(11.90f, 9.80f);
    glEnd();

    // Set line width for the lines
    glLineWidth(2.0f);

    // Draw lines (structure and bracing)
    glBegin(GL_LINES);
        glVertex2f(11.10f, 9.20f); glVertex2f(12.10f, 9.20f);

        glVertex2f(11.10f, 9.20f); glVertex2f(11.10f, 6.45f);
        glVertex2f(12.10f, 9.20f); glVertex2f(12.10f, 6.45f);

        glVertex2f(11.10f, 9.20f); glVertex2f(12.10f, 8.40f);
        glVertex2f(12.10f, 8.40f); glVertex2f(11.08f, 7.60f);

        glVertex2f(11.08f, 7.60f); glVertex2f(12.10f, 7.10f);
        glVertex2f(12.10f, 7.10f); glVertex2f(11.78f, 6.45f);

        glVertex2f(11.31f, 6.45f); glVertex2f(11.08f, 7.10f);
        glVertex2f(11.08f, 7.10f); glVertex2f(12.10f, 7.60f);

        glVertex2f(12.10f, 7.60f); glVertex2f(11.09f, 8.40f);
        glVertex2f(11.09f, 8.40f); glVertex2f(12.10f, 9.20f);
    glEnd();

    // Reset line width for future drawing
    glLineWidth(1.0f);
}
void drawCar4(float x, float y, float r, float g, float b, float scale, float move) {
    glPushMatrix();
    glTranslatef(move, 0.0f, 0.0f);
    glColor3ub((int)r, (int)g, (int)b);
    glBegin(GL_POLYGON);
        glVertex2f(x - 1.0f * scale, y);
        glVertex2f(x + 1.0f * scale, y);
        glVertex2f(x + 1.0f * scale, y + 0.5f * scale);
        glVertex2f(x - 1.0f * scale, y + 0.5f * scale);
    glEnd();
    glColor3ub((int)(r*0.8), (int)(g*0.8), (int)(b*0.8));
    glBegin(GL_POLYGON);
        glVertex2f(x - 0.6f * scale, y + 0.5f * scale);
        glVertex2f(x + 0.6f * scale, y + 0.5f * scale);
        glVertex2f(x + 0.4f * scale, y + 1.0f * scale);
        glVertex2f(x - 0.4f * scale, y + 1.0f * scale);
    glEnd();
    glColor3ub(20, 20, 20);
    drawCircle(0.25f * scale, x - 0.6f * scale, y, 20, 20, 20);
    drawCircle(0.25f * scale, x + 0.6f * scale, y, 20, 20, 20);
    glPopMatrix();
}

// 3. For clouds, make a helper:
void drawCloudsMoving(float move) {
    // (use your existing cloud positions, but add move to x)
    float cx[] = {-13.0f, -14.2f, -11.8f, -13.5f, -12.4f, 2.0f, 3.2f, 0.8f, 2.0f, 10.0f, 11.0f, 12.0f, 11.0f};
    float cy[] = {13.0f, 13.2f, 13.1f, 14.0f, 14.1f, 12.5f, 12.7f, 12.7f, 13.4f, 12.2f, 13.1f, 13.6f, 14.3f};
    float cr[] = {2.1f, 1.7f, 1.6f, 1.2f, 1.0f, 1.0f, 1.2f, 1.2f, 0.9f, 1.1f, 1.3f, 1.0f, 0.8f};
    for(int i=0;i<13;i++) {
        glPushMatrix();
        glTranslatef(move, 0.0f, 0.0f);
        drawCircle(cr[i], cx[i], cy[i], 108, 124, 139);
        glPopMatrix();
    }
}

void handleKeypress(unsigned char key, int x, int y) {
    if (key == 'd' || key == 'D') {
        isDay = true;
        glutPostRedisplay();
    }
    if (key == 'n' || key == 'N') {
        isDay = false;
        glutPostRedisplay();
    }
    if (key == 'r' || key == 'R') {
        rainOn = !rainOn;
        glutPostRedisplay();
    }
}

void update4(int value) {
    if (!animationPaused) {
        // Lane 1 (rightward)
        for(int i = 0; i < NUM_CARS; ++i) {
            car1_x[i] += car1_speed[i];
            if(car1_x[i] > 20.5f) car1_x[i] = -20.5f;
        }
        // Lane 2 (leftward)
        for(int i = 0; i < NUM_CARS; ++i) {
            car2_x[i] += car2_speed[i];
            if(car2_x[i] < -20.5f) car2_x[i] = 20.5f;
        }

        car_lane1_move += 0.08f;
        if(car_lane1_move > 44.0f) car_lane1_move -= 44.0f;
        car_lane2_move -= 0.06f;
        if(car_lane2_move < -44.0f) car_lane2_move += 44.0f;
        cloud_move += 0.015f;
        if(cloud_move > 44.0f) cloud_move -= 44.0f;
        cargo_ship_move -= 0.05f;
        if (cargo_ship_move < -40.0f) cargo_ship_move = 25.0f;
        oil_ship_move += 0.03f;
        if (oil_ship_move > 40.0f) oil_ship_move = -25.0f;
        smoke_offset_c1 += 0.04f; if (smoke_offset_c1 > 4.0f) smoke_offset_c1 = 0.0f;
        smoke_offset_c2 += 0.03f; if (smoke_offset_c2 > 4.0f) smoke_offset_c2 = 0.0f;
        smoke_offset_c3 += 0.05f; if (smoke_offset_c3 > 4.0f) smoke_offset_c3 = 0.0f;
        smoke_offset_c4 += 0.035f; if (smoke_offset_c4 > 4.0f) smoke_offset_c4 = 0.0f;
        smoke_offset_c5 += 0.038f; if (smoke_offset_c5 > 4.0f) smoke_offset_c5 = 0.0f;
        smoke_offset_c6 += 0.032f; if (smoke_offset_c6 > 4.0f) smoke_offset_c6 = 0.0f;
        smoke_offset_c7 += 0.028f; if (smoke_offset_c7 > 4.0f) smoke_offset_c7 = 0.0f;
        smoke_offset_c8 += 0.025f; if (smoke_offset_c8 > 4.0f) smoke_offset_c8 = 0.0f;
        smoke_offset_c9 += 0.030f; if (smoke_offset_c9 > 4.0f) smoke_offset_c9 = 0.0f;

        if (rainOn) {
            int dropsPerFrame = 12;
            for (int d = 0; d < dropsPerFrame && dropCount < MAX_DROPS; ++d) {
                dropX[dropCount] = (rand() % 4000 / 100.0f) - 20.0f;
                dropY[dropCount] = 15.0f;
                dropSpeed[dropCount] = globalRainSpeed;
                dropCount++;
            }
            for (int i = 0; i < dropCount; ) {
                dropY[i] -= dropSpeed[i];
                if (dropY[i] <= -10.0f) {
                    dropX[i] = dropX[dropCount - 1];
                    dropY[i] = dropY[dropCount - 1];
                    dropSpeed[i] = dropSpeed[dropCount - 1];
                    dropCount--;
                } else {
                    i++;
                }
            }
        } else {
            dropCount = 0;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(20, update4, 0);
}
void display() {
   glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    drawSky4();
    dirtyRiver();
    mainRoad();
    brokenPartRiver();
    roadEdges();
    sideFactory1();
    sideFactory2();
    sideFactory3();
    sideFactory4();
    c1();
    c4();
    c2();
    c3();
    c5();
    c7();
    c6();
    c8();
    c9();
    c11();
    c10();
    powerstation();

    small_building();
    mobile_tower1();
    mobile_tower2();
    house();

    // Cars on upper lane (move left)
    drawCar4(-16.0f, 1.90f, 0, 255, 255, 1.5f, car_lane2_move);
    drawCar4(-10.0f, 1.90f, 255, 0, 255, 1.5f, car_lane2_move);
    drawCar4(-4.0f, 1.90f, 0, 255, 127, 1.5f, car_lane2_move);
    drawCar4(2.0f, 1.90f, 255, 255, 255, 1.5f, car_lane2_move);
    drawCar4(8.0f, 1.90f, 128, 0, 128, 1.5f, car_lane2_move);
    drawCar4(14.0f, 1.90f, 128, 128, 0, 1.5f, car_lane2_move);
    drawCar4(-16.0f, 0.30f, 255, 0, 0, 1.5f, car_lane1_move);
    drawCar4(-10.0f, 0.30f, 0, 255, 0, 1.5f, car_lane1_move);
    drawCar4(-4.0f, 0.30f, 0, 0, 255, 1.5f, car_lane1_move);
    drawCar4(2.0f, 0.30f, 255, 255, 0, 1.5f, car_lane1_move);
    drawCar4(8.0f, 0.30f, 255, 105, 180, 1.5f, car_lane1_move);
    drawCar4(14.0f, 0.30f, 255, 140, 0, 1.5f, car_lane1_move);
    drawCloudsMoving(cloud_move);

    // Animated cars, lane 2 (left, y=1.90)
    for(int i = 0; i < NUM_CARS; ++i) {
        glPushMatrix();
        glTranslatef(car2_x[i], 0.0f, 0.0f);
        drawCar4(0.0f, car2_y[i], car2_color[i][0], car2_color[i][1], car2_color[i][2], 1.5f, 0.0f);
        glPopMatrix();
    }
    for(int i = 0; i < NUM_CARS; ++i) {
        glPushMatrix();
        glTranslatef(car1_x[i], 0.0f, 0.0f);
        drawCar4(0.0f, car1_y[i], car1_color[i][0], car1_color[i][1], car1_color[i][2], 1.5f, 0.0f);
        glPopMatrix();
    }

    oilShip();
    cargo_ship();
    ground();
    soil_land();

    cutted_tree();
    soil_layer();
    // (these are the top coordinates for each chimney, adjust as needed)
    drawSmoke(-8.90f, 7.50f, smoke_offset_c1); // c1 chimney top
    drawSmoke(-6.60f, 8.50f, smoke_offset_c2); // c2 chimney top
    drawSmoke(-5.65f, 6.90f, smoke_offset_c3); // c3 chimney top
    drawSmoke(-5.40f, 10.00f, smoke_offset_c4); // c4 chimney top
    drawSmoke(-4.00f, 8.50f, smoke_offset_c5); // c5
    drawSmoke(1.00f, 9.10f, smoke_offset_c6);  // c6
    drawSmoke(3.60f, 9.60f, smoke_offset_c7);  // c7
    drawSmoke(6.70f, 12.00f, smoke_offset_c8); // c8
    drawSmoke(8.40f, 14.00f, smoke_offset_c9); // c9
    if (rainOn)
        drawDrops();

    glutSwapBuffers();
}

int main(int argc, char** argv) {
 glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1000, 800);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("From Green to Grey");
    srand((unsigned int)time(0)); // <-- add this line
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(handleKeypress);
    glutMouseFunc(handleMouse);
    glutTimerFunc(20, update4, 0);
    glutMainLoop();
    return 0;
}

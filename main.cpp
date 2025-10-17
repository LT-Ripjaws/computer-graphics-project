#include <GL/gl.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <stdio.h>
#include <string.h>

float  tx = 10, bx = 10, rx = 10, sx = 10, hx = 0;
float sun2Y = 150;
float sun3Y = 280;
bool sunSetting = true;
bool sunRising = true;          // Sun rising state
float birdX[3] = { -50.0f, -150.0f, -250.0f };  // start off-screen
float birdY[3] = { 400.0f, 420.0f, 440.0f };    // different heights
float birdSpeed = 1.5f;
bool isPaused = false;
bool isMorning = false; // Start with night scene

enum SceneState { MORNING, AFTERNOON, EVENING, NIGHT };
SceneState currentScene = MORNING;

struct HumanData {
    float x, y;
    float speed;
};

const int HUMAN_COUNT = 5;
HumanData humans[HUMAN_COUNT] = {
    {50, 90, 0.5},
    {120, 90, 0.3},
    {200, 90, 0.4},
    {300, 90, 0.6},
    {400, 90, 0.2},
};

bool isRaining = false;

const int MAX_RAINDROPS = 1000;
struct Raindrop {
    float x, y;
    float speed;
};

Raindrop raindrops[MAX_RAINDROPS];


#define STAR_COUNT 100
#define SHOOTING_STAR_COUNT 3
#define FIREFLY_COUNT 30


void keyboard(unsigned char key, int x, int y) {
    if (key == 'r' || key == 'R') {
        isRaining = !isRaining;
    }

    if (key == 32) {
        isPaused = !isPaused;
    }

    glutPostRedisplay();
}

void initRain() {
    for (int i = 0; i < MAX_RAINDROPS; ++i) {
        raindrops[i].x = rand() % 500;
        raindrops[i].y = rand() % 500;
        raindrops[i].speed = 2 + static_cast<float>(rand() % 5);
    }
}

void specialKey(int key, int x, int y) {
    int totalScenes = 4; // EVENING, NIGHT, MORNING, AFTERNOON
    if (key == GLUT_KEY_RIGHT)
        currentScene = static_cast<SceneState>((currentScene + 1) % totalScenes); // next scene
    else if (key == GLUT_KEY_LEFT)
        currentScene = static_cast<SceneState>((currentScene - 1 + totalScenes) % totalScenes); // previous scene (wraps correctly)
    glutPostRedisplay();
}


void circle(GLfloat rx, GLfloat ry, GLfloat cx, GLfloat cy)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i <= 360; i++) {
        float angle = i * 3.1416f / 180.0f;
        float x = rx * cos(angle);
        float y = ry * sin(angle);
        glVertex2f((x + cx), (y + cy));
    }
    glEnd();
}

void round(GLfloat rx, GLfloat ry, GLfloat cx, GLfloat cy)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i <= 360; i++) {
        float angle = i * 3.1416f / 180.0f;
        float x = rx * cos(angle);
        float y = ry * sin(angle);
        glVertex2f((x + cx), (y + cy));
    }
    glEnd();
}

struct Firefly {
    float x, y;
    float brightness;
    float delta;
};
Firefly fireflies[FIREFLY_COUNT];

void drawBird(float x, float y) {
    glColor3ub(0, 0, 0);  // black birds
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(x, y);
    glVertex2f(x + 10, y + 5);
    glVertex2f(x + 10, y + 5);
    glVertex2f(x + 20, y);
    glEnd();
}

void drawBirds() {
    for (int i = 0; i < 3; i++) {
        drawBird(birdX[i], birdY[i]);
    }
}


struct Star {
    float x, y, brightness;
    float delta;
};

struct ShootingStar {
    float x, y, speedX, speedY;
    bool active;
};


void generateFireflies() {
    for (int i = 0; i < FIREFLY_COUNT; ++i) {
        fireflies[i].x = rand() % 500;
        fireflies[i].y = 60 + rand() % 120; // Ground to low trees (Y range)
        fireflies[i].brightness = 0.2f + (float)(rand() % 80) / 100.0f;
        fireflies[i].delta = 0.01f + (float)(rand() % 5) / 1000.0f;
    }
}

Star stars[STAR_COUNT];
ShootingStar shootingStars[SHOOTING_STAR_COUNT];

void generateStars() {
    for (int i = 0; i < STAR_COUNT; ++i) {
        stars[i].x = rand() % 500;
        stars[i].y = 250 + rand() % 250;
        stars[i].brightness = 0.5f + (float)(rand() % 50) / 100.0f;
        stars[i].delta = 0.005f + (float)(rand() % 10) / 1000.0f;
    }
    for (int i = 0; i < SHOOTING_STAR_COUNT; ++i) {
        shootingStars[i].x = rand() % 500;
        shootingStars[i].y = 400 + rand() % 100;
        shootingStars[i].speedX = -1.5f;
        shootingStars[i].speedY = -1.0f;
        shootingStars[i].active = true;
    }
}

void updateClouds()
{
    rx += 0.1;  // Control cloud speed
    if (rx > 500)
        rx = -500;  // Reset position after moving off screen
}

void drawFireflies() {
    glPointSize(3); // Slightly bigger than stars
    glBegin(GL_POINTS);
    for (int i = 0; i < FIREFLY_COUNT; ++i) {
        glColor3f(fireflies[i].brightness, fireflies[i].brightness, 0.1f); // Yellow-green glow
        glVertex2f(fireflies[i].x, fireflies[i].y);
    }
    glEnd();
}

void updateFireflies() {
    for (int i = 0; i < FIREFLY_COUNT; ++i) {
        fireflies[i].brightness += fireflies[i].delta;
        if (fireflies[i].brightness > 1.0f || fireflies[i].brightness < 0.2f)
            fireflies[i].delta *= -1;

        // Optional: slow hovering/jitter
        fireflies[i].x += (rand() % 3 - 1) * 0.1f;
        fireflies[i].y += (rand() % 3 - 1) * 0.1f;
    }
}

void drawStars() {
    glPointSize(2);
    glBegin(GL_POINTS);
    for (int i = 0; i < STAR_COUNT; ++i) {
        glColor3f(stars[i].brightness, stars[i].brightness, stars[i].brightness);
        glVertex2f(stars[i].x, stars[i].y);
    }
    glEnd();
}

void updateStars() {
    for (int i = 0; i < STAR_COUNT; ++i) {
        stars[i].brightness += stars[i].delta;
        if (stars[i].brightness > 1.0f || stars[i].brightness < 0.4f)
            stars[i].delta *= -1;
    }
}

void drawShootingStars() {
    glColor3ub(255, 255, 255);
    for (int i = 0; i < SHOOTING_STAR_COUNT; ++i) {
        if (shootingStars[i].active) {
            glBegin(GL_LINES);
            glVertex2f(shootingStars[i].x, shootingStars[i].y);
            glVertex2f(shootingStars[i].x + 10, shootingStars[i].y + 5);
            glEnd();
        }
    }
}

void updateShootingStars() {
    for (int i = 0; i < SHOOTING_STAR_COUNT; ++i) {
        if (shootingStars[i].active) {
            shootingStars[i].x += shootingStars[i].speedX;
            shootingStars[i].y += shootingStars[i].speedY;
            if (shootingStars[i].x < 0 || shootingStars[i].y < 0) {
                shootingStars[i].x = rand() % 500;
                shootingStars[i].y = 400 + rand() % 100;
            }
        }
    }
    updateStars();
    updateFireflies();
     glutPostRedisplay();

}

void drawRain() {
    glColor3ub(173, 216, 230); // light blue for raindrops
    glBegin(GL_LINES);
    for (int i = 0; i < MAX_RAINDROPS; ++i) {
        glVertex2f(raindrops[i].x, raindrops[i].y);
        glVertex2f(raindrops[i].x, raindrops[i].y - 10); // short vertical line
    }
    glEnd();
}


void drawHills() {
    glColor3ub(100, 150, 0); // dark blue-gray for hills
    glBegin(GL_POLYGON);
    glVertex2f(0, 200);
    glVertex2f(100, 250);
    glVertex2f(200, 190);
    glVertex2f(300, 260);
    glVertex2f(400, 240);
    glVertex2f(500, 180);
    glVertex2f(500, 0);
    glVertex2f(0, 0);
    glEnd();
}


void Human(float x, float y)
{
    float scale = 0.9f;  // Scaling factor to reduce human size

    // Legs
    glColor3ub(30, 30, 150); // Blue pants
    glBegin(GL_POLYGON);
    glVertex2f(x - 5 * scale, y);
    glVertex2f(x + 5 * scale, y);
    glVertex2f(x + 3 * scale, y - 30 * scale);
    glVertex2f(x - 3 * scale, y - 30 * scale);
    glEnd();

    // Body
    glColor3ub(200, 0, 0); // Red shirt
    glBegin(GL_POLYGON);
    glVertex2f(x - 6 * scale, y);
    glVertex2f(x + 6 * scale, y);
    glVertex2f(x + 6 * scale, y + 40 * scale);
    glVertex2f(x - 6 * scale, y + 40 * scale);
    glEnd();

    // Head
    glColor3ub(255, 220, 180); // Skin tone
    circle(6 * scale, 7 * scale, x, y + 50 * scale);

    // Arms
    glColor3ub(200, 0, 0); // Red shirt sleeves
    glBegin(GL_POLYGON);
    glVertex2f(x - 6 * scale, y + 30 * scale);
    glVertex2f(x - 15 * scale, y + 20 * scale);
    glVertex2f(x - 15 * scale, y + 10 * scale);
    glVertex2f(x - 6 * scale, y + 20 * scale);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(x + 6 * scale, y + 30 * scale);
    glVertex2f(x + 15 * scale, y + 20 * scale);
    glVertex2f(x + 15 * scale, y + 10 * scale);
    glVertex2f(x + 6 * scale, y + 20 * scale);
    glEnd();

    // Eyes
    glColor3ub(0, 0, 0);
    circle(1 * scale, 1 * scale, x - 2 * scale, y + 52 * scale);
    circle(1 * scale, 1 * scale, x + 2 * scale, y + 52 * scale);

    // Hat
    glColor3ub(30, 30, 30);
    glBegin(GL_POLYGON);
    glVertex2f(x - 8 * scale, y + 55 * scale);
    glVertex2f(x + 8 * scale, y + 55 * scale);
    glVertex2f(x + 6 * scale, y + 60 * scale);
    glVertex2f(x - 6 * scale, y + 60 * scale);
    glEnd();
}




// Green Bushes
void Bushes()
{
    // 1st Bushes
    glColor3ub(0, 128, 0);
    circle(20, 30, 20, 180);
    circle(20, 30, 40, 210);
    circle(20, 30, 60, 180);


    // 2nd Bushes
    glColor3ub(154, 205, 50);
    circle(20, 30, 430, 180);
    circle(20, 30, 450, 210);
    circle(20, 30, 470, 180);


    // 3rd Bushes
    glColor3ub(0, 128, 0);
    circle(20, 30, 490, 180);
    circle(20, 30, 510, 210);
}


// Front Road
void road()
{
    glColor3ub(0, 128, 0);
    glBegin(GL_POLYGON);
    glVertex2d(0, 0);
    glVertex2d(500, 0);
    glVertex2d(500, 75);
    glVertex2d(0, 75);
    glEnd();


    // car road
    glColor3ub(255, 255, 255);
    glBegin(GL_POLYGON);
    glVertex2d(0, 0);
    glVertex2d(500, 0);
    glVertex2d(500, 55);
    glVertex2d(0, 55);
    glEnd();


    glColor3ub(105, 105, 105);
    glBegin(GL_POLYGON);
    glVertex2d(0, 0);
    glVertex2d(500, 0);
    glVertex2d(500, 50);
    glVertex2d(0, 50);
    glEnd();


    glColor3ub(255, 255, 255);
    glBegin(GL_POLYGON);
    glVertex2d(15, 20);
    glVertex2d(50, 20);
    glVertex2d(50, 30);
    glVertex2d(15, 30);
    glEnd();


    glColor3ub(255, 255, 255);
    glBegin(GL_POLYGON);
    glVertex2d(65, 20);
    glVertex2d(100, 20);
    glVertex2d(100, 30);
    glVertex2d(65, 30);
    glEnd();


    glColor3ub(255, 255, 255);
    glBegin(GL_POLYGON);
    glVertex2d(115, 20);
    glVertex2d(150, 20);
    glVertex2d(150, 30);
    glVertex2d(115, 30);
    glEnd();


    glColor3ub(255, 255, 255);
    glBegin(GL_POLYGON);
    glVertex2d(165, 20);
    glVertex2d(200, 20);
    glVertex2d(200, 30);
    glVertex2d(165, 30);
    glEnd();


    glColor3ub(255, 255, 255);
    glBegin(GL_POLYGON);
    glVertex2d(215, 20);
    glVertex2d(250, 20);
    glVertex2d(250, 30);
    glVertex2d(215, 30);
    glEnd();


    glColor3ub(255, 255, 255);
    glBegin(GL_POLYGON);
    glVertex2d(265, 20);
    glVertex2d(300, 20);
    glVertex2d(300, 30);
    glVertex2d(265, 30);
    glEnd();


    glColor3ub(255, 255, 255);
    glBegin(GL_POLYGON);
    glVertex2d(315, 20);
    glVertex2d(350, 20);
    glVertex2d(350, 30);
    glVertex2d(315, 30);
    glEnd();


    glColor3ub(255, 255, 255);
    glBegin(GL_POLYGON);
    glVertex2d(365, 20);
    glVertex2d(400, 20);
    glVertex2d(400, 30);
    glVertex2d(365, 30);
    glEnd();


    glColor3ub(255, 255, 255);
    glBegin(GL_POLYGON);
    glVertex2d(415, 20);
    glVertex2d(450, 20);
    glVertex2d(450, 30);
    glVertex2d(415, 30);
    glEnd();


    glColor3ub(255, 255, 255);
    glBegin(GL_POLYGON);
    glVertex2d(465, 20);
    glVertex2d(500, 20);
    glVertex2d(500, 30);
    glVertex2d(465, 30);
    glEnd();


}


void sun()
{
    glColor3ub(255, 255, 0);
    circle(20, 30, 450, 450);
}


void sun2() {
    // Sun with gradient effect
    for (int i = 30; i > 0; i -= 2) {
        float factor = i / 30.0f;
        glColor3f(1.0f, 0.7f + 0.3f * factor, 0.1f * factor);
        circle(i, i, 250, sun2Y);
    }

    // Sun glare effect
    glColor4f(1.0, 0.8, 0.4, 0.3); // Yellow with transparency
    circle(40, 40, 250, sun2Y);

    // Sun rays
    glColor4f(1.0, 0.8, 0.3, 0.2);
    for (int i = 0; i < 12; i++) {
        float angle = i * 30 * 3.1416f / 180.0f;
        float dx = cos(angle) * 60;
        float dy = sin(angle) * 60;
        glBegin(GL_TRIANGLES);
        glVertex2f(250, sun2Y);
        glVertex2f(250 + dx, sun2Y + dy);
        glVertex2f(250 + dx * 1.2, sun2Y + dy * 1.2);
        glEnd();
    }
}


void tree()
{
    // back tree
    glColor3ub(139, 69, 19);
    glBegin(GL_POLYGON);
    glVertex2d(75, 180);
    glVertex2d(85, 180);
    glVertex2d(85, 350);
    glVertex2d(75, 350);
    glEnd();


    glColor3ub(0, 128, 0);


    circle(30, 40, 85, 370);
    circle(20, 30, 90, 340);
    circle(20, 30, 65, 395);


    // forward tree
    glColor3ub(0, 100, 0);
    circle(40, 50, 45, 360);
    glColor3ub(0, 100, 0);
    circle(30, 30, 60, 330);
    circle(20, 30, 30, 300);
    circle(20, 30, 60, 300);


    glColor3ub(139, 69, 19);
    glBegin(GL_POLYGON);
    glVertex2d(40, 180);
    glVertex2d(50, 180);
    glVertex2d(50, 296);
    glVertex2d(60, 320);
    glVertex2d(55, 326);
    glVertex2d(50, 300);
    glVertex2d(50, 350);
    glVertex2d(45, 350);
    glVertex2d(45, 310);
    glEnd();


}
void little_tree()
{
    // 2nd tree
    glColor3ub(139, 69, 19);
    glBegin(GL_POLYGON);
    glVertex2d(65, 60);
    glVertex2d(75, 60);
    glVertex2d(75, 100);
    glVertex2d(65, 100);
    glEnd();


    glColor3ub(0, 100, 0);
    circle(15, 20, 65, 110);
    circle(15, 20, 75, 110);
    circle(15, 20, 70, 130);


    // 1st tree
    glColor3ub(139, 69, 19);
    glBegin(GL_POLYGON);
    glVertex2d(0, 60);
    glVertex2d(10, 60);
    glVertex2d(10, 100);
    glVertex2d(0, 100);
    glEnd();


    glColor3ub(0, 100, 0);
    circle(15, 20, 0, 110);
    circle(15, 20, 10, 110);
    circle(15, 20, 5, 130);


    // 3rd tree
    glColor3ub(139, 69, 19);
    glBegin(GL_POLYGON);
    glVertex2d(125, 60);
    glVertex2d(135, 60);
    glVertex2d(135, 100);
    glVertex2d(125, 100);
    glEnd();


    glColor3ub(0, 100, 0);
    circle(15, 20, 125, 110);
    circle(15, 20, 135, 110);
    circle(15, 20, 130, 130);


    // 4th tree
    glColor3ub(139, 69, 19);
    glBegin(GL_POLYGON);
    glVertex2d(190, 60);
    glVertex2d(200, 60);
    glVertex2d(200, 100);
    glVertex2d(190, 100);
    glEnd();


    glColor3ub(0, 100, 0);
    circle(15, 20, 190, 110);
    circle(15, 20, 200, 110);
    circle(15, 20, 195, 130);


    // tree 5
    glColor3ub(139, 69, 19);
    glBegin(GL_POLYGON);
    glVertex2d(300, 60);
    glVertex2d(310, 60);
    glVertex2d(310, 100);
    glVertex2d(300, 100);
    glEnd();


    glColor3ub(0, 100, 0);
    circle(15, 20, 300, 110);
    circle(15, 20, 310, 110);
    circle(15, 20, 305, 130);




    // tree 6
    glColor3ub(139, 69, 19);
    glBegin(GL_POLYGON);
    glVertex2d(365, 60);
    glVertex2d(375, 60);
    glVertex2d(375, 100);
    glVertex2d(365, 100);
    glEnd();


    glColor3ub(0, 100, 0);
    circle(15, 20, 365, 110);
    circle(15, 20, 375, 110);
    circle(15, 20, 370, 130);


    // tree 7
    glColor3ub(139, 69, 19);
    glBegin(GL_POLYGON);
    glVertex2d(425, 60);
    glVertex2d(435, 60);
    glVertex2d(435, 100);
    glVertex2d(425, 100);
    glEnd();


    glColor3ub(0, 100, 0);
    circle(15, 20, 425, 110);
    circle(15, 20, 435, 110);
    circle(15, 20, 430, 130);


    // tree 8
    glColor3ub(139, 69, 19);
    glBegin(GL_POLYGON);
    glVertex2d(490, 60);
    glVertex2d(500, 60);
    glVertex2d(500, 100);
    glVertex2d(490, 100);
    glEnd();


    glColor3ub(0, 100, 0);
    circle(15, 20, 490, 110);
    circle(15, 20, 500, 110);
    circle(15, 20, 495, 130);
}

void drawBuildings(int color1,int color2,int color3)
{
    // Building 1 (left)
    glColor3ub(150, 150, 160);
    glBegin(GL_POLYGON);
    glVertex2d(50, 180);
    glVertex2d(100, 180);
    glVertex2d(100, 280);
    glVertex2d(50, 280);
    glEnd();

    glColor3ub(110, 150, 160);
    glBegin(GL_POLYGON);
    glVertex2d(10, 180);
    glVertex2d(50, 180);
    glVertex2d(50, 280);
    glVertex2d(10, 280);
    glEnd();


    glColor3ub(color1,color2,color3);
    for (int y = 190; y <= 270; y += 20)
    {
        for (int x = 60; x <= 85; x += 15)
        {
            glBegin(GL_POLYGON);
            glVertex2d(x, y);
            glVertex2d(x+8, y);
            glVertex2d(x+8, y+10);
            glVertex2d(x, y+10);
            glEnd();
        }
    }


    // Building 2

// Building 2 (center-left)
    glColor3ub(180, 160, 140); // Tan
    glBegin(GL_POLYGON);
    glVertex2d(120, 180);   // Bottom left
    glVertex2d(180, 180);   // Bottom right
    glVertex2d(180, 360);   // Top right
    glVertex2d(120, 360);   // Top left
    glEnd();

// Windows for Building 2
    glColor3ub(color1,color2,color3);
    for (int y = 190; y <= 325; y += 30)    // Y: evenly spaced to top
    {
        for (int x = 132; x <= 156; x += 20)    // X: 2 vertical window rows
        {
            glBegin(GL_POLYGON);
            glVertex2d(x, y);
            glVertex2d(x + 12, y);
            glVertex2d(x + 12, y + 22); // Taller window (22 high)
            glVertex2d(x, y + 22);
            glEnd();
        }
    }


// Building 3 (center-right)
    glColor3ub(200, 180, 200); // Light purple
    glBegin(GL_POLYGON);
    glVertex2d(220, 180);
    glVertex2d(280, 180);
    glVertex2d(280, 320);  // Slightly taller
    glVertex2d(220, 320);
    glEnd();

// Windows for Building 3
    glColor3ub(color1,color2,color3);
    for (int y = 190; y <= 300; y += 30)
    {
        for (int x = 230; x <= 255; x += 25)
        {
            glBegin(GL_POLYGON);
            glVertex2d(x, y);
            glVertex2d(x+15, y);
            glVertex2d(x+15, y+20);
            glVertex2d(x, y+20);
            glEnd();
        }
    }

    // Building 4
    glColor3ub(160, 180, 200);
    glBegin(GL_POLYGON);
    glVertex2d(320, 180);
    glVertex2d(380, 180);
    glVertex2d(380, 370);
    glVertex2d(320, 370);
    glEnd();

    glColor3ub(color1,color2,color3);
    for (int y = 190; y <= 335; y += 30)
    {
        for (int x = 330; x <= 350; x += 20)
        {
            glBegin(GL_POLYGON);
            glVertex2d(x, y);
            glVertex2d(x+14, y);
            glVertex2d(x+14, y+20);
            glVertex2d(x, y+20);
            glEnd();
        }
    }

    // Building 5
    glColor3ub(140, 120, 100);
    glBegin(GL_POLYGON);
    glVertex2d(400, 180);
    glVertex2d(450, 180);
    glVertex2d(450, 260);
    glVertex2d(400, 260);
    glEnd();

    glColor3ub(color1,color2,color3);
    for (int y = 190; y <= 240; y += 20)
    {
        for (int x = 410; x <= 435; x += 15)
        {
            glBegin(GL_POLYGON);
            glVertex2d(x, y);
            glVertex2d(x+8, y);
            glVertex2d(x+8, y+10);
            glVertex2d(x, y+10);
            glEnd();
        }
    }





    // --------------------
    // Building 8 - Behind Building 1 (tall, darker)
    glColor3ub(60, 70, 80); // Dark gray-blue
    glBegin(GL_POLYGON);
    glVertex2d(40, 200);   // Slightly behind
    glVertex2d(80, 200);
    glVertex2d(80, 330);   // Peeking taller than building 1
    glVertex2d(40, 330);
    glEnd();

    glColor3ub(color1, color2, color3);
    for (int y = 210; y <= 310; y += 25)
    {
        glBegin(GL_POLYGON);
        glVertex2d(48, y);
        glVertex2d(62, y);
        glVertex2d(62, y+15);
        glVertex2d(48, y+15);
        glEnd();
    }

    // --------------------
    // Building 9 - Front right of Building 5
    glColor3ub(130, 160, 130); // Green-gray tone
    glBegin(GL_POLYGON);
    glVertex2d(390, 160);     // Lower base
    glVertex2d(430, 160);
    glVertex2d(430, 230);
    glVertex2d(390, 230);
    glEnd();

    glColor3ub(color1, color2, color3);
    for (int y = 170; y <= 215; y += 20)
    {
        glBegin(GL_POLYGON);
        glVertex2d(398, y);
        glVertex2d(412, y);
        glVertex2d(412, y+10);
        glVertex2d(398, y+10);
        glEnd();
    }

    // Building 10 (small but tall)
    glColor3ub(100, 120, 130); // Dark cyan tone
    glBegin(GL_POLYGON);
    glVertex2d(470, 180);
    glVertex2d(500, 180);
    glVertex2d(500, 340);
    glVertex2d(470, 340);
    glEnd();

    glColor3ub(color1, color2, color3);
    for (int y = 190; y <= 320; y += 25)
    {
        glBegin(GL_POLYGON);
        glVertex2d(478, y);
        glVertex2d(490, y);
        glVertex2d(490, y+18);
        glVertex2d(478, y+18);
        glEnd();
    }


}

void clouds2()
{
    glPushMatrix();
    glTranslatef(rx, 0, 0);

    // 1st cloud
    glColor3ub(255, 255, 255);
    circle(20, 30, 460, 460);
    circle(15, 20, 445, 460);
    circle(15, 20, 475, 460);

    // 2nd cloud
    circle(20, 30, 390, 420);
    circle(15, 20, 405, 420);
    circle(15, 20, 375, 420);

    // 2nd cloud
    circle(20, 30, 90, 460);
    circle(15, 20, 110, 460);
    circle(15, 20, 70, 460);


    // 2nd cloud
    circle(20, 30, 185, 430);
    circle(15, 20, 205, 430);
    circle(15, 20, 165, 430);


    glPopMatrix();
}


void car() {
    glPushMatrix();
    glTranslatef(tx, 0, 0);
    glColor3ub(255, 0, 0);
    glBegin(GL_POLYGON);
    glVertex2d(410, 40);
    glVertex2d(490, 40);
    glVertex2d(485, 70);
    glVertex2d(410, 70);
    glEnd();


    glColor3ub(255, 0, 0);
    glBegin(GL_POLYGON);
    glVertex2d(420, 70);
    glVertex2d(475, 70);
    glVertex2d(465, 100);
    glVertex2d(430, 100);
    glEnd();


    // car window
    glColor3ub(220, 220, 220);
    glBegin(GL_POLYGON);
    glVertex2d(425, 70);
    glVertex2d(445, 70);
    glVertex2d(445, 90);
    glVertex2d(430, 90);
    glEnd();


    // car window
    glColor3ub(220, 220, 220);
    glBegin(GL_POLYGON);
    glVertex2d(450, 70);
    glVertex2d(470, 70);
    glVertex2d(465, 90);
    glVertex2d(450, 90);
    glEnd();


    // car wheel
    glColor3ub(0, 0, 0);
    circle(10, 14, 435, 40);
    circle(10, 14, 465, 40);


    glColor3ub(245, 245, 245);
    circle(6, 10, 435, 40);
    circle(6, 10, 465, 40);


    glPopMatrix();


    glutPostRedisplay();

}
void car2() {
    glPushMatrix();
    glTranslatef(bx, 0, 0);
    glColor3ub(0, 0, 255);
    glBegin(GL_POLYGON);
    glVertex2d(410, 40);
    glVertex2d(490, 40);
    glVertex2d(485, 70);
    glVertex2d(410, 70);
    glEnd();


    glColor3ub(0,0,255);
    glBegin(GL_POLYGON);
    glVertex2d(420, 70);
    glVertex2d(475, 70);
    glVertex2d(465, 100);
    glVertex2d(430, 100);
    glEnd();


    // car window
    glColor3ub(220, 220, 220);
    glBegin(GL_POLYGON);
    glVertex2d(425, 70);
    glVertex2d(445, 70);
    glVertex2d(445, 90);
    glVertex2d(430, 90);
    glEnd();


    // car window
    glColor3ub(220, 220, 220);
    glBegin(GL_POLYGON);
    glVertex2d(450, 70);
    glVertex2d(470, 70);
    glVertex2d(465, 90);
    glVertex2d(450, 90);
    glEnd();


    // car wheel
    glColor3ub(0, 0, 0);
    circle(10, 14, 435, 40);
    circle(10, 14, 465, 40);


    glColor3ub(245, 245, 245);
    circle(6, 10, 435, 40);
    circle(6, 10, 465, 40);


    glPopMatrix();


    glutPostRedisplay();

}

void truck() {
    glPushMatrix();
    glTranslatef(bx, 0, 0);
    glColor3ub(127, 255, 212);
    glBegin(GL_POLYGON);
    glVertex2d(450, 40);
    glVertex2d(505, 40);
    glVertex2d(505, 110);
    glVertex2d(450, 110);
    glEnd();


    glColor3ub(220, 20, 60);
    glBegin(GL_POLYGON);
    glVertex2d(505, 40);
    glVertex2d(535, 40);
    glVertex2d(535, 70);
    glVertex2d(505, 70);
    glEnd();


    glColor3ub(220, 20, 60);
    glBegin(GL_POLYGON);
    glVertex2d(505, 70);
    glVertex2d(525, 70);
    glVertex2d(515, 90);
    glVertex2d(505, 90);
    glEnd();
    // window
    glColor3ub(220, 220, 220);
    glBegin(GL_POLYGON);
    glVertex2d(505, 70);
    glVertex2d(520, 70);
    glVertex2d(515, 85);
    glVertex2d(505, 85);
    glEnd();
    // wheels
    glColor3ub(0, 0, 0);
    circle(10, 14, 460, 40);
    circle(10, 14, 510, 40);


    glColor3ub(245, 245, 245);
    circle(6, 10, 460, 40);
    circle(6, 10, 510, 40);


    glPopMatrix();

    glutPostRedisplay();
}


void flower() {
    glColor3ub(255, 0, 0);
    circle(3, 5, 450, 210);
    circle(3, 5, 455, 205);
    circle(3, 5, 455, 215);
    circle(3, 5, 460, 210);
    glColor3ub(255, 215, 0);
    circle(3, 5, 455, 210);


    glColor3ub(255, 0, 0);
    circle(3, 5, 440, 195);
    circle(3, 5, 440, 185);
    circle(3, 5, 435, 190);
    circle(3, 5, 445, 190);
    glColor3ub(255, 215, 0);
    circle(3, 5, 440, 190);


    glColor3ub(255, 0, 0);
    circle(3, 5, 470, 195);
    circle(3, 5, 470, 185);
    circle(3, 5, 465, 190);
    circle(3, 5, 475, 190);
    glColor3ub(255, 215, 0);
    circle(3, 5, 470, 190);


    // left side flower


    glColor3ub(255, 0, 0);
    circle(3, 5, 30, 205);
    circle(3, 5, 30, 195);
    circle(3, 5, 25, 200);
    circle(3, 5, 35, 200);
    glColor3ub(255, 215, 0);
    circle(3, 5, 30, 200);




    glColor3ub(255, 215, 0);
    circle(3, 5, 10, 215);
    circle(3, 5, 10, 205);
    circle(3, 5, 5, 210);
    circle(3, 5, 15, 210);
    glColor3ub(255, 0, 0);
    circle(3, 5, 10, 210);
}


void roadLight(int color1, int color2, int color3)
{
    glColor3ub(0, 0, 0);
    glBegin(GL_POLYGON);
    glVertex2d(80, 50);
    glVertex2d(85, 50);
    glVertex2d(85, 180);
    glVertex2d(80, 180);
    glEnd();


    glBegin(GL_POLYGON);
    glVertex2d(65, 150);
    glVertex2d(100, 150);
    glVertex2d(100, 155);
    glVertex2d(65, 155);
    glEnd();


    glColor3ub(color1,color2,color3);
    circle(10, 15, 83, 180);
}


void campAndFire()
{
    float cx = 250, cy = 100; // center position

    // Tent
    glColor3ub(139, 69, 19); // Brown tent
    glBegin(GL_TRIANGLES);
    glVertex2f(cx - 30, cy);
    glVertex2f(cx + 30, cy);
    glVertex2f(cx, cy + 60);
    glEnd();

    glColor3ub(160, 82, 45); // Lighter flap
    glBegin(GL_POLYGON);
    glVertex2f(cx - 5, cy);
    glVertex2f(cx + 5, cy);
    glVertex2f(cx + 5, cy + 40);
    glVertex2f(cx - 5, cy + 40);
    glEnd();

    // Campfire logs
    glColor3ub(139, 69, 19);
    glBegin(GL_POLYGON);
    glVertex2f(cx - 10, cy - 10);
    glVertex2f(cx + 10, cy + 10);
    glVertex2f(cx + 7, cy + 13);
    glVertex2f(cx - 13, cy - 7);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(cx + 10, cy - 10);
    glVertex2f(cx - 10, cy + 10);
    glVertex2f(cx - 7, cy + 13);
    glVertex2f(cx + 13, cy - 7);
    glEnd();

    // Fire (simple flicker using circles)
    float flicker = (rand() % 5) * 0.2f;

    glColor3ub(255, 140, 0); // orange
    circle(6 + flicker, 8 + flicker, cx, cy + 10);

    glColor3ub(255, 69, 0); // red
    circle(4 + flicker, 6 + flicker, cx + 2, cy + 15);

    glColor3ub(255, 255, 0); // yellow
    circle(3 + flicker, 5 + flicker, cx - 2, cy + 20);
}


void displayNightScene() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Sky background (night)
    glColor3ub(5, 5, 30);
    glBegin(GL_POLYGON);
    glVertex2d(0, 0);
    glVertex2d(500, 0);
    glVertex2d(500, 500);
    glVertex2d(0, 500);
    glEnd();

    drawStars();
    drawShootingStars();

    // Moon
    glColor3ub(255, 255, 180);
    circle(20, 30, 450, 450);
    drawHills();
    drawBuildings(255, 255, 200);
    Bushes();

    // Grass
    glColor3ub(0, 170, 0);
    glBegin(GL_POLYGON);
    glVertex2d(0, 0);
    glVertex2d(500, 0);
    glVertex2d(500, 180);
    glVertex2d(0, 180);
    glEnd();

    little_tree();
    road();
    clouds2();
    tree();
    roadLight(255, 255, 200);
    campAndFire();
    truck();

    flower();
    drawFireflies();
    if (isRaining) {
    drawRain();
}
    glColor3ub(255, 255, 255);
    glRasterPos2f(380, 470);
    const char* s = "Night";
    for (int i = 0; s[i]; ++i)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, s[i]);

}

void displayMorningScene() {
    glClear(GL_COLOR_BUFFER_BIT);

   // Sky gradient for morning
    glBegin(GL_POLYGON);
    // Top of sky (darker blue)
    glColor3ub(20, 50, 100);
    glVertex2d(0, 500);
    glVertex2d(500, 500);

    // Middle of sky
    glColor3ub(100, 180, 255);
    glVertex2d(500, 250);
    glVertex2d(0, 250);
    glEnd();

    // Horizon glow (warmer near sun)
    glBegin(GL_POLYGON);
    glColor3ub(100, 180, 255);
    glVertex2d(0, 250);
    glVertex2d(500, 250);




    // Near sun position
    if (sun2Y > 0) {
        glColor3ub(255, 200, 100);
    } else {
        glColor3ub(100, 180, 255);
    }
    glVertex2d(500, 0);
    glVertex2d(0, 0);
    glEnd();



    // Sun (drawn early to appear behind clouds)
    sun2();

    drawHills();

    drawBirds();
    drawBuildings(200, 220, 255);    // Reuse existing buildings
    Bushes();

    // Green ground
    glColor3ub(0, 210, 0);
    glBegin(GL_POLYGON);
    glVertex2d(0, 0);
    glVertex2d(500, 0);
    glVertex2d(500, 180);
    glVertex2d(0, 180);
    glEnd();

    little_tree();
    road();
    clouds2();
    campAndFire();
    Human(230, 110);
    tree();


    roadLight(255, 255, 255);
    truck();
    car();
    flower();
    if (isRaining) {
    drawRain();
}
    glColor3ub(255, 255, 255);
    glRasterPos2f(380, 470);
    const char* s = "Morning";
    for (int i = 0; s[i]; ++i)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, s[i]);

}



void displayAfternoonScene() {
     glClear(GL_COLOR_BUFFER_BIT);

    // Sky background with gradient
    glBegin(GL_POLYGON);
    glColor3ub(100, 180, 255); // Light blue at top
    glVertex2d(0, 500);
    glVertex2d(500, 500);
    glColor3ub(135, 206, 235); // Sky blue
    glVertex2d(500, 200);
    glVertex2d(0, 200);
    glEnd();

    // Middle of sky
    glColor3ub(100, 180, 255);
    glVertex2d(500, 250);
    glVertex2d(0, 250);
    glEnd();


    // Sun
    sun();

    // Clouds
    clouds2();

    drawHills();

    drawBirds();
    // Draw medium-sized buildings (positioned behind trees)
    drawBuildings(200,220,255);



    // Bushes along the road
    Bushes();

        // Green ground
    glColor3ub(0, 210, 0);
    glBegin(GL_POLYGON);
    glVertex2d(0, 0);
    glVertex2d(500, 0);
    glVertex2d(500, 180);
    glVertex2d(0, 180);
    glEnd();


    little_tree();
    road();
    clouds2();

    tree();

    // Road
    road();
     for (int i = 0; i < HUMAN_COUNT; ++i) {
    Human(humans[i].x, humans[i].y);
}
    roadLight(255, 255, 255);
    // Vehicles
    car();
    car2();
    flower();
    if (isRaining) {
    drawRain();
}

    glColor3ub(255, 255, 255);
    glRasterPos2f(380, 470);
    const char* s = "Afternoon";
    for (int i = 0; s[i]; ++i)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, s[i]);


}

void displayEveningScene() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Evening sky: orange-pink gradient
    glBegin(GL_POLYGON);
    glColor3ub(255, 140, 80);   glVertex2d(0, 500);
    glColor3ub(255, 100, 150);  glVertex2d(500, 500);
    glColor3ub(38, 20, 60);     glVertex2d(500, 0);
    glColor3ub(30, 10, 30);     glVertex2d(0, 0);
    glEnd();

    drawStars();

    // Sun setting (bottom right)
    for (int i = 30; i > 0; i -= 2) {
        float factor = i / 30.0f;
        glColor3f(1.0f, 0.5f + 0.5f * factor, 0.1f * factor);
        circle(i, i, 350, sun3Y);
    }
    glColor4f(1.0, 0.6, 0.2, 0.3);
    circle(45, 45, 450, sun3Y);

    clouds2();
    drawHills();
    drawBuildings(255, 255, 200);
    Bushes();
        // Green ground
    glColor3ub(0, 190, 0);
    glBegin(GL_POLYGON);
    glVertex2d(0, 0);
    glVertex2d(500, 0);
    glVertex2d(500, 180);
    glVertex2d(0, 180);
    glEnd();

    road();

    for (int i = 0; i < 2; ++i) {
    Human(humans[i].x, humans[i].y);
}
    little_tree();
    tree();
    drawBirds();

    // Streetlights glowing
    roadLight(255, 255, 200);

    car();

    truck();
    drawFireflies();

    if (isRaining) {
        drawRain();
    }

    flower();

    // Time display: "Evening"
    glColor3ub(255, 255, 255);
    glRasterPos2f(380, 470);
    const char* s = "Evening";
    for (int i = 0; s[i]; ++i)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, s[i]);


}




void timer(int v) {
    if (!isPaused){
    updateShootingStars();

    updateClouds();

    // Update sun position (rising)
    if (sunRising && sun2Y < 245) {
        sun2Y += 0.9;
    } else {
        sunRising = false;
    }

    if (sunSetting && sun3Y > 230) {
        sun3Y -= 0.2;
    } else {
        sunSetting = false;
    }

    for (int i = 0; i < 3; i++) {
    birdX[i] += birdSpeed;
    if (birdX[i] > 520) {   // reset when off screen
        birdX[i] = -60.0f;
    }
    }

    for (int i = 0; i < HUMAN_COUNT; ++i) {
    humans[i].x += humans[i].speed;

    // Wrap around when off-screen
    if (humans[i].x > 520) {
        humans[i].x = -20.0f;  // reset to start from left again
    }
}

    if (isRaining) {
    for (int i = 0; i < MAX_RAINDROPS; ++i) {
        raindrops[i].y -= raindrops[i].speed;
        if (raindrops[i].y < 0) {
            raindrops[i].y = 500;
            raindrops[i].x = rand() % 500;
        }
    }
}
    // Car movement
        tx += 3.5;
        if (tx > 0)
            tx = -500;
        bx += 2.2;
        if (bx > 0)
        bx = -510;



    }
    glutPostRedisplay();  // Add this before glutTimerFunc()
    glutTimerFunc(33, timer, 0);
}

void init(void)
{
    glClearColor(0.05, 0.05, 0.2, 1.0); // night sky
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, 500, 0, 500);
    srand((unsigned)time(0));
    generateStars();
    generateFireflies();
    initRain();
}



void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);

    switch (currentScene) {
        case NIGHT:
            displayNightScene();
            break;
        case MORNING:
            displayMorningScene();
            break;
        case AFTERNOON:
            displayAfternoonScene();
            break;
        case EVENING:
            displayEveningScene();
            break;
    }

    glFlush();
    glutSwapBuffers();
}


int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Chronoscape");
    glutSpecialFunc(specialKey);
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    return 0;
}

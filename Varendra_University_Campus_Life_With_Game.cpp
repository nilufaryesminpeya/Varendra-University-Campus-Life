
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

const float PI = 3.1415926f;

float day = 0.0f;
float cloudA = 0, cloudB = 420;
float studentA = 0, studentB = 0;
float petalA = 0, petalB = 0;

bool paused = false;

// game variables
bool gameMode = false;
bool gameOver = false;
bool gameWon = false;
int gameScore = 0;
int gameTicks = 0;
float basketX = 600;
const int FLOWER_COUNT = 5;
float flowerX[FLOWER_COUNT];
float flowerY[FLOWER_COUNT];

struct Color {
    float r, g, b;
};

float clamp01(float x) {
    if (x < 0) return 0;
    if (x > 1) return 1;
    return x;
}

Color blend(Color a, Color b, float t) {
    Color c;
    c.r = a.r + (b.r - a.r) * t;
    c.g = a.g + (b.g - a.g) * t;
    c.b = a.b + (b.b - a.b) * t;
    return c;
}

void setColor(float r, float g, float b) {
    glColor3f(r, g, b);
}

void rect(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void circle(float x, float y, float r, int n = 40) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    for (int i = 0; i <= n; i++) {
        float a = 2 * PI * i / n;
        glVertex2f(x + cos(a) * r, y + sin(a) * r);
    }

    glEnd();
}

void line(float x1, float y1, float x2, float y2,
          float width = 2) {
    glLineWidth(width);
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

void printText(float x, float y, const char* str,
               void* font = GLUT_BITMAP_HELVETICA_18) {
    glRasterPos2f(x, y);

    for (int i = 0; str[i] != '\0'; i++) {
        glutBitmapCharacter(font, str[i]);
    }
}

Color skyColor(float t, bool top) {
    Color morningTop = {0.24f, 0.48f, 0.72f};
    Color noonTop = {0.30f, 0.67f, 0.90f};
    Color sunsetTop = {0.39f, 0.24f, 0.48f};
    Color nightTop = {0.015f, 0.025f, 0.11f};

    Color morningBottom = {0.95f, 0.68f, 0.51f};
    Color noonBottom = {0.73f, 0.88f, 0.95f};
    Color sunsetBottom = {0.98f, 0.43f, 0.28f};
    Color nightBottom = {0.08f, 0.12f, 0.25f};

    Color a = top ? morningTop : morningBottom;
    Color b = top ? noonTop : noonBottom;
    Color c = top ? sunsetTop : sunsetBottom;
    Color d = top ? nightTop : nightBottom;

    if (t < 0.33f)
        return blend(a, b, t / 0.33f);

    if (t < 0.68f)
        return blend(b, c, (t - 0.33f) / 0.35f);

    return blend(c, d, (t - 0.68f) / 0.32f);
}

// ---------------- SKY ----------------

void drawSky() {
    Color bottom = skyColor(day, false);
    Color top = skyColor(day, true);

    glBegin(GL_QUADS);

    glColor3f(bottom.r, bottom.g, bottom.b);
    glVertex2f(0, 0);
    glVertex2f(1200, 0);

    glColor3f(top.r, top.g, top.b);
    glVertex2f(1200, 700);
    glVertex2f(0, 700);

    glEnd();
}

void drawSunMoon() {
    float sunAlpha = 1 - clamp01((day - 0.52f) / 0.18f);

    float sx = 100 + 1000 * day;
    float sy = 510 + 65 * sin(PI * day);

    glColor4f(1.0f, 0.77f, 0.40f, sunAlpha * 0.18f);
    circle(sx, sy, 58);

    glColor4f(1.0f, 0.83f, 0.52f, sunAlpha);
    circle(sx, sy, 35);

    float moonAlpha = clamp01((day - 0.56f) / 0.20f);

    glColor4f(0.95f, 0.96f, 1.0f, moonAlpha);
    circle(940, 535, 31);

    glColor4f(0.025f, 0.045f, 0.13f, moonAlpha);
    circle(955, 547, 27);
}

void drawStars() {
    float alpha = clamp01((day - 0.65f) / 0.25f);

    if (alpha <= 0) return;

    glColor4f(1, 1, 0.85f, alpha);
    glPointSize(2);

    glBegin(GL_POINTS);

    for (int i = 0; i < 120; i++) {
        float x = (i * 137 + 51) % 1200;
        float y = 330 + ((i * 83 + 29) % 340);
        glVertex2f(x, y);
    }

    glEnd();
}

// ---------------- CLOUDS ----------------

void drawCloud(float x, float y, float s) {
    glColor4f(1.0f, 1.0f, 1.0f, 0.85f);

    rect(x, y - 12 * s, x + 75 * s, y + 5 * s);

    circle(x + 12 * s, y + 5 * s, 18 * s);
    circle(x + 32 * s, y + 17 * s, 25 * s);
    circle(x + 55 * s, y + 12 * s, 22 * s);
    circle(x + 72 * s, y + 3 * s, 15 * s);
}

void drawClouds() {
    drawCloud(cloudA, 535, 1.0f);
    drawCloud(cloudB, 430, 0.75f);
}

// ---------------- DISTANT SCENERY ----------------

void drawDistantTrees() {
    setColor(0.20f, 0.34f, 0.32f);

    for (int x = 0; x <= 1200; x += 95) {
        circle(x, 250, 55);
        circle(x + 35, 265, 48);
    }
}

void drawSportsArea() {
    setColor(0.19f, 0.40f, 0.30f);
    rect(915, 250, 1190, 390);

    setColor(0.72f, 0.55f, 0.40f);
    rect(950, 260, 1175, 355);

    setColor(0.95f, 0.88f, 0.76f);
    glLineWidth(2);

    glBegin(GL_LINE_LOOP);
    glVertex2f(950, 260);
    glVertex2f(1175, 260);
    glVertex2f(1175, 355);
    glVertex2f(950, 355);
    glEnd();

    line(1062, 260, 1062, 355, 2);
    circle(1062, 307, 22);

    setColor(0.18f, 0.19f, 0.22f);
    rect(1150, 360, 1158, 415);

    setColor(0.92f, 0.45f, 0.22f);
    rect(1135, 407, 1174, 413);

    setColor(0.95f, 0.88f, 0.72f);
    line(1140, 407, 1147, 390, 2);
    line(1170, 407, 1163, 390, 2);
}

// ---------------- UNIVERSITY BUILDING ----------------

void drawUniversity() {
    float night = clamp01((day - 0.62f) / 0.25f);

    setColor(0.22f, 0.25f, 0.31f);
    rect(285, 185, 880, 455);

    setColor(0.78f, 0.74f, 0.66f);
    rect(300, 200, 865, 445);

    setColor(0.88f, 0.83f, 0.73f);
    rect(320, 315, 845, 430);

    setColor(0.19f, 0.24f, 0.32f);

    glBegin(GL_POLYGON);
    glVertex2f(275, 445);
    glVertex2f(890, 445);
    glVertex2f(845, 480);
    glVertex2f(320, 480);
    glEnd();

    setColor(0.76f, 0.60f, 0.43f);
    rect(295, 438, 870, 447);

    setColor(0.42f, 0.38f, 0.34f);
    rect(300, 305, 865, 315);

    for (int x = 350; x <= 790; x += 73) {
        setColor(0.15f, 0.28f, 0.39f);
        rect(x, 350, x + 42, 405);

        setColor(0.68f, 0.77f, 0.80f);
        rect(x + 19, 350, x + 22, 405);
        rect(x, 376, x + 42, 379);

        glColor4f(1.0f, 0.72f, 0.34f, night);
        rect(x + 2, 352, x + 17, 374);
        rect(x + 24, 381, x + 40, 403);

        setColor(0.15f, 0.28f, 0.39f);
        rect(x, 225, x + 42, 280);

        setColor(0.68f, 0.77f, 0.80f);
        rect(x + 19, 225, x + 22, 280);

        glColor4f(1.0f, 0.70f, 0.32f, night);
        rect(x + 2, 227, x + 17, 278);
    }

    // university entrance
    setColor(0.22f, 0.28f, 0.35f);
    rect(515, 200, 650, 305);

    setColor(0.55f, 0.69f, 0.74f);
    rect(525, 200, 580, 292);
    rect(585, 200, 640, 292);

    setColor(0.85f, 0.77f, 0.59f);
    rect(580, 200, 585, 305);

    // sign board
    setColor(0.12f, 0.20f, 0.29f);
    rect(450, 452, 720, 475);

    setColor(1.0f, 0.91f, 0.73f);
    printText(473, 460, "VARENDRA UNIVERSITY");
}

// ---------------- LIBRARY ----------------

void drawLibrary() {
    float night = clamp01((day - 0.62f) / 0.25f);

    setColor(0.70f, 0.73f, 0.72f);
    rect(920, 255, 1100, 390);

    setColor(0.23f, 0.31f, 0.39f);
    rect(915, 385, 1105, 405);

    setColor(0.83f, 0.77f, 0.66f);
    rect(930, 270, 1090, 380);

    for (int x = 945; x <= 1055; x += 55) {
        setColor(0.15f, 0.27f, 0.38f);
        rect(x, 300, x + 38, 365);

        glColor4f(1.0f, 0.74f, 0.38f, night);
        rect(x + 3, 303, x + 35, 362);
    }

    setColor(0.12f, 0.20f, 0.29f);
    rect(950, 375, 1070, 397);

    setColor(1, 1, 1);
    printText(966, 382, "LIBRARY");
}

// ---------------- CAFETERIA ----------------

void drawCafe() {
    float night = clamp01((day - 0.62f) / 0.25f);

    setColor(0.80f, 0.67f, 0.52f);
    rect(25, 270, 210, 380);

    setColor(0.18f, 0.23f, 0.31f);

    glBegin(GL_TRIANGLES);
    glVertex2f(15, 380);
    glVertex2f(220, 380);
    glVertex2f(117, 430);
    glEnd();

    setColor(0.84f, 0.32f, 0.28f);
    rect(30, 365, 205, 378);

    setColor(0.14f, 0.25f, 0.34f);
    rect(45, 300, 190, 355);

    glColor4f(1.0f, 0.72f, 0.36f, night);
    rect(50, 305, 185, 350);

    setColor(0.15f, 0.20f, 0.27f);
    rect(85, 270, 145, 330);

    setColor(1.0f, 0.92f, 0.75f);
    printText(65, 393, "CAMPUS CAFE");
}

// ---------------- TREES AND GARDEN ----------------

void drawTree(float x, float y, float s) {
    glPushMatrix();

    glTranslatef(x, y, 0);
    glScalef(s, s, 1);

    setColor(0.29f, 0.18f, 0.13f);
    rect(-8, 0, 8, 95);

    line(0, 50, -35, 110, 7);
    line(0, 65, 38, 125, 7);

    setColor(0.26f, 0.42f, 0.31f);
    circle(-28, 112, 31);
    circle(10, 132, 38);
    circle(42, 115, 30);
    circle(-2, 100, 32);

    setColor(0.48f, 0.65f, 0.42f);
    circle(-27, 120, 12);
    circle(12, 143, 14);
    circle(42, 120, 11);

    glPopMatrix();
}

void drawGarden() {
    setColor(0.18f, 0.38f, 0.25f);
    rect(0, 190, 300, 260);

    setColor(0.25f, 0.43f, 0.29f);
    rect(20, 205, 195, 225);

    for (int x = 30; x < 190; x += 25) {
        setColor(0.92f, 0.56f, 0.66f);
        circle(x, 230, 7);

        setColor(1.0f, 0.83f, 0.47f);
        circle(x, 230, 3);
    }

    drawTree(35, 220, 0.8f);
    drawTree(170, 220, 0.8f);

    // bench
    setColor(0.40f, 0.23f, 0.15f);
    rect(75, 205, 145, 215);
    rect(80, 190, 86, 205);
    rect(135, 190, 141, 205);
}

// ---------------- CAMPUS ROAD ----------------

void drawRoad() {
    setColor(0.24f, 0.27f, 0.31f);
    rect(0, 0, 1200, 170);

    setColor(0.78f, 0.76f, 0.67f);
    rect(0, 165, 1200, 170);

    setColor(0.90f, 0.84f, 0.67f);

    for (int x = 0; x < 1200; x += 150) {
        rect(x, 78, x + 75, 83);
    }

    // sidewalk
    setColor(0.67f, 0.65f, 0.59f);
    rect(0, 170, 1200, 190);
}

// ---------------- STUDENTS ----------------

void drawStudent(float x, float y, float s,
                 float r, float g, float b,
                 float movement) {
    glPushMatrix();

    glTranslatef(x, y, 0);
    glScalef(s, s, 1);

    float leg = sin(movement) * 12;

    // legs
    setColor(0.16f, 0.18f, 0.23f);
    line(-5, 25, -7 + leg, 0, 5);
    line(5, 25, 7 - leg, 0, 5);

    // shoes
    setColor(0.10f, 0.11f, 0.14f);
    line(-7 + leg, 0, 0 + leg, 0, 5);
    line(7 - leg, 0, 14 - leg, 0, 5);

    // body
    setColor(r, g, b);
    rect(-12, 25, 12, 65);

    // arms
    setColor(r, g, b);
    line(-10, 58, -19 + leg * 0.4f, 35, 5);
    line(10, 58, 19 - leg * 0.4f, 35, 5);

    // head
    setColor(0.91f, 0.70f, 0.56f);
    circle(0, 78, 14);

    // hair
    setColor(0.17f, 0.13f, 0.12f);
    circle(-2, 85, 13);

    // eyes
    setColor(0.12f, 0.12f, 0.12f);
    circle(5, 80, 1.5f);

    glPopMatrix();
}

// ---------------- STREET LIGHTS ----------------

void drawLamp(float x) {
    float night = clamp01((day - 0.62f) / 0.25f);

    setColor(0.17f, 0.19f, 0.22f);
    rect(x - 3, 185, x + 3, 320);

    setColor(0.17f, 0.19f, 0.22f);
    line(x, 315, x + 20, 330, 5);

    glColor4f(1.0f, 0.82f, 0.48f, night);
    circle(x + 22, 328, 9);
}

void drawPetals() {
    setColor(0.96f, 0.68f, 0.77f);

    circle(petalA, 365, 5);
    circle(petalA + 35, 320, 4);
    circle(petalB, 405, 5);
    circle(petalB + 25, 350, 4);
}

// ---------------- FLOWER CATCH GAME ----------------

void resetFlower(int i) {
    flowerX[i] = 50 + rand() % 1100;
    flowerY[i] = 650 + rand() % 250;
}

void resetGame() {
    gameScore = 0;
    gameTicks = 0;
    gameOver = false;
    gameWon = false;
    basketX = 600;

    for (int i = 0; i < FLOWER_COUNT; i++) {
        resetFlower(i);
        flowerY[i] += i * 100;
    }
}

void drawGameFlower(float x, float y) {
    setColor(1.0f, 0.55f, 0.72f);
    circle(x - 7, y, 6);
    circle(x + 7, y, 6);
    circle(x, y - 7, 6);
    circle(x, y + 7, 6);

    setColor(1.0f, 0.85f, 0.25f);
    circle(x, y, 4);
}

void drawBasket() {
    setColor(0.48f, 0.25f, 0.12f);
    glBegin(GL_QUADS);
    glVertex2f(basketX - 65, 185);
    glVertex2f(basketX + 65, 185);
    glVertex2f(basketX + 48, 225);
    glVertex2f(basketX - 48, 225);
    glEnd();

    setColor(0.88f, 0.67f, 0.35f);
    line(basketX - 65, 225, basketX + 65, 225, 6);
    line(basketX - 45, 190, basketX - 35, 220, 3);
    line(basketX, 190, basketX, 220, 3);
    line(basketX + 45, 190, basketX + 35, 220, 3);
}

void drawGame() {
    for (int i = 0; i < FLOWER_COUNT; i++) {
        drawGameFlower(flowerX[i], flowerY[i]);
    }

    drawBasket();

    setColor(1.0f, 1.0f, 1.0f);
    printText(20, 605, "CAMPUS FLOWER CATCH");

    char scoreText[80];
    sprintf(scoreText, "SCORE: %d / 10", gameScore);
    printText(20, 575, scoreText);

    int secondsLeft = 30 - gameTicks / 33;
    if (secondsLeft < 0) secondsLeft = 0;

    char timeText[80];
    sprintf(timeText, "TIME LEFT: %d SECONDS", secondsLeft);
    printText(20, 545, timeText);

    printText(20, 22, "LEFT / RIGHT ARROWS: MOVE BASKET");
    printText(20, 48, "G: RESTART GAME   C: CAMPUS MODE   SPACE: PAUSE");

    if (gameOver) {
        setColor(1.0f, 0.95f, 0.65f);

        if (gameWon)
            printText(470, 365, "YOU WIN! GREAT JOB!");
        else
            printText(440, 365, "GAME OVER! TRY AGAIN");

        printText(455, 335, "PRESS G TO PLAY AGAIN");
    }
}

// ---------------- DISPLAY ----------------

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawSky();
    drawStars();
    drawSunMoon();
    drawClouds();

    drawDistantTrees();
    drawSportsArea();

    drawUniversity();
    drawLibrary();
    drawCafe();
    drawGarden();

    drawRoad();

    drawTree(350, 175, 0.75f);
    drawTree(865, 175, 0.75f);

    drawLamp(310);
    drawLamp(880);

    drawPetals();

    drawStudent(450 + studentA, 170, 0.85f,
                0.25f, 0.40f, 0.65f, studentA * 0.1f);

    drawStudent(620 + studentB, 170, 0.90f,
                0.72f, 0.30f, 0.36f, studentB * 0.1f);

    drawStudent(800 - studentA, 170, 0.82f,
                0.32f, 0.48f, 0.36f, studentA * 0.1f);

    if (gameMode) {
        drawGame();
    }

    // heading
    setColor(1, 1, 1);
    printText(20, 665, "VARENDRA UNIVERSITY");

    if (day < 0.25f)
        printText(20, 635, "MORNING");

    else if (day < 0.55f)
        printText(20, 635, "AFTERNOON");

    else if (day < 0.78f)
        printText(20, 635, "SUNSET");

    else
        printText(20, 635, "NIGHT");

    if (!gameMode) {
        printText(20, 22, "SPACE: PAUSE / RESUME");
        printText(20, 48, "G: PLAY FLOWER CATCH GAME");
        printText(1000, 22, "ESC: EXIT");
    } else {
        printText(1000, 22, "ESC: EXIT");
    }

    glutSwapBuffers();
}

// ---------------- ANIMATION ----------------

void update(int value) {
    if (!paused) {
        day += 0.0015f;

        if (day > 1.0f)
            day = 0.0f;

        cloudA += 0.9f;
        cloudB += 0.65f;

        if (cloudA > 1250) cloudA = -100;
        if (cloudB > 1250) cloudB = -100;

        studentA += 1.5f;
        studentB += 1.1f;

        if (studentA > 120) studentA = 0;
        if (studentB > 100) studentB = 0;

        petalA += 1.4f;
        petalB += 1.0f;

        if (petalA > 1200) petalA = -50;
        if (petalB > 1200) petalB = -50;

        if (gameMode && !gameOver) {
            gameTicks++;

            for (int i = 0; i < FLOWER_COUNT; i++) {
                flowerY[i] -= 3.5f + (i % 3) * 0.5f;

                if (flowerY[i] <= 225 &&
                    flowerY[i] >= 175 &&
                    flowerX[i] >= basketX - 65 &&
                    flowerX[i] <= basketX + 65) {

                    gameScore++;
                    resetFlower(i);

                    if (gameScore >= 10) {
                        gameOver = true;
                        gameWon = true;
                    }

                } else if (flowerY[i] < 165) {
                    resetFlower(i);
                }
            }

            if (gameTicks >= 990 && !gameOver) {
                gameOver = true;
                gameWon = false;
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(30, update, 0);
}

// ---------------- KEYBOARD ----------------

void keyboard(unsigned char key, int x, int y) {
    if (key == 32)
        paused = !paused;

    if (key == 27)
        exit(0);

    if (key == 'g' || key == 'G') {
        gameMode = true;
        paused = false;
        resetGame();
    }

    if (key == 'c' || key == 'C') {
        gameMode = false;
        paused = false;
    }

    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    if (gameMode && !gameOver) {
        if (key == GLUT_KEY_LEFT) {
            basketX -= 35;
        }

        if (key == GLUT_KEY_RIGHT) {
            basketX += 35;
        }

        if (basketX < 70) basketX = 70;
        if (basketX > 1130) basketX = 1130;
    }

    glutPostRedisplay();
}

// ---------------- INITIALIZATION ----------------

void init() {
    glClearColor(0, 0, 0, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, 1200, 0, 700);

    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    srand((unsigned int)time(NULL));

    for (int i = 0; i < FLOWER_COUNT; i++) {
        resetFlower(i);
        flowerY[i] += i * 100;
    }
}

// ---------------- MAIN FUNCTION ----------------

int main(int argc, char** argv) {
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(1200, 700);
    glutInitWindowPosition(50, 30);

    glutCreateWindow(
        "Varendra University - A Day in Campus Life"
    );

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(30, update, 0);

    glutMainLoop();

    return 0;
}


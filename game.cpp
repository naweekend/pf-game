// ============================================================
//  game.cpp  –  Rush Hour Game
//  Department of Computing
//
//  HOW TO BUILD AND RUN:
//    1. bash install-libraries.sh   (only needed once)
//    2. make
//    3. ./game
//
//  This is the main file you will edit to build your game.
//  Read the comments carefully – every section is explained.
// ============================================================

#include "util.h"   // drawing helpers (DrawCircle, DrawSquare, etc.)
#include "sprite.h" // DrawSprite / LoadSprite
#include "text.h"   // DrawTextFont / TextWidth
#include <iostream> // for cout / cin
#include <string>   // for string
#include <cmath>    // for cos, sin, sqrt, etc.
#include <cstdlib>
#include <ctime>

using namespace std;

// ============================================================
//  GLOBAL VARIABLES
//  Variables declared here are accessible from every function.
//  Think of them as the "memory" of your game.
// ============================================================

// Position of the player's car (x = horizontal, y = vertical).
// (0, 0) is the bottom-left corner of the window.

// The player's score (increases as the game progresses).
int score = 0;

// Controls which direction the demo car is moving.
// true  -> moving left
// false -> moving right
bool movingLeft = true;

// ============================================================
//  SetCanvasSize
//
//  Sets up the coordinate system for the game window.
//  After this call, positions go from (0,0) at the
//  bottom-left to (width-1, height-1) at the top-right.
//
//  You do NOT need to change this function.
// ============================================================
int windowWidth = 960 + 320;
int windowHeight = 960;
void SetCanvasSize(int width, int height)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1); // map pixels to screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// 20x20 grid logic
const int GRID_ROWS = 20;
const int GRID_COLS = 20;
const int CELL_SIZE = 48;

int grid[20][20] = {
    {0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 2, 0},
    {0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 2, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0},
    {1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 2, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 1, 1, 0, 0},
    {0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 2, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0}};

int colToXCoord(int col)
{
    return col * CELL_SIZE;
}

int XCoordToCol(int x)
{
    return x / CELL_SIZE;
}

int rowToYCoord(int row)
{
    return (GRID_ROWS - 1 - row) * CELL_SIZE;
}

int YCoordToRow(int y)
{
    return GRID_ROWS - 1 - int(y / CELL_SIZE);
}

void drawRoadPiece(int x, int y)
{
    // 0, 90, 180, 270
    // int rot = 90 * (rand() % 4);
    DrawSprite("assets/sprites/road/road_piece.png", x + CELL_SIZE / 2, y + CELL_SIZE / 2, 0, 1);
}

// handle variants
int roofVariant[GRID_ROWS][GRID_COLS] = {0};

void initRoofVariants()
{
    for (int i = 0; i < GRID_ROWS - 1; i++)
    {
        for (int j = 0; j < GRID_COLS - 1; j++)
        {
            if (grid[i][j] == 1 &&
                grid[i][j + 1] == 1 &&
                grid[i + 1][j] == 1 &&
                grid[i + 1][j + 1] == 1)
            {
                roofVariant[i][j] = 1 + (rand() % 3);
            }
        }
    }
}

void drawBuilding(int x, int y, int variant)
{
    switch (variant)
    {
    case 1:
        DrawSprite("assets/final/roof-1.png", x + CELL_SIZE, y - 3, 0, 0.1);
        break;
    case 2:
        DrawSprite("assets/final/roof-2.png", x + CELL_SIZE, y - 3, 0, 0.1);
        break;
    case 3:
        DrawSprite("assets/final/roof-3.png", x + CELL_SIZE, y - 3, 0, 0.1);
        break;
    default:
        DrawSprite("assets/final/roof-1.png", x + CELL_SIZE, y - 3, 0, 0.1);
        break;
    }
}

void drawObstacle(int x, int y, int variant)
{
    // 0, 90, 180, 270
    // int rot = 90 * (rand() % 4);
    DrawSprite("assets/final/obstacle-1.png", x + CELL_SIZE / 2, (y + CELL_SIZE / 2) - 2, 0, 0.05);
}

void drawRoadPieces(int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int x = colToXCoord(j);
            int y = rowToYCoord(i);

            if (grid[i][j] == 0 or grid[i][j] == 3)
            {
                // DrawSquare(x, y, CELL_SIZE, colors[WHITE]);
                drawRoadPiece(x, y);
            }
        }
    }
}

void drawBuildings(int rows, int cols)
{
    for (int i = 0; i < rows - 1; i++)
    {
        for (int j = 0; j < cols - 1; j++)
        {
            if (grid[i][j] == 1 &&
                grid[i][j + 1] == 1 &&
                grid[i + 1][j] == 1 &&
                grid[i + 1][j + 1] == 1)
            {
                int x = colToXCoord(j);
                int y = rowToYCoord(i);
                drawBuilding(x, y, roofVariant[i][j]);
            }
        }
    }
}

void drawObstacles(int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int x = colToXCoord(j);
            int y = rowToYCoord(i);

            if (grid[i][j] == 2)
            {
                // DrawSquare(x, y, CELL_SIZE, colors[WHITE]);
                drawObstacle(x, y, 1);
            }
        }
    }
}

void drawGrid(int rows, int cols)
{
    drawRoadPieces(rows, cols);
    drawBuildings(rows, cols);
    drawObstacles(rows, cols);
}

// ============================================================
//  drawCar
//
//  Draws the player's car as a white square at (carX, carY).
//  To change the car's appearance, modify what's inside here.
// ============================================================

bool leftKeyDown = false;
bool rightKeyDown = false;
bool upKeyDown = false;
bool downKeyDown = false;
bool spaceKeyDown = false;

float posX = 96.0f;
float posY = 48.0f;
int carX = 96;
int carY = 48;
float carAngle = 0.0f;
float speed = 0.0f;

const float TURN_SPEED = 4.0f;
const float ACCELERATION = 0.6f;
const float MAX_SPEED = 5.0f;
const float DAMPING = 0.85f;

void drawCar()
{
    DrawSprite("./assets/final/yellow-taxi.png", carX + CELL_SIZE / 2, carY + CELL_SIZE / 2, carAngle, 0.05); // x, y, rotation, scale
}

int collidingWith = 0;
int lastCollision = 0;
bool isCellSolid(float x, float y, int &collidingWith)
{
    int col = (int)floor(x / CELL_SIZE);
    int row = GRID_ROWS - 1 - (int)floor(y / CELL_SIZE);

    // check the window boundaries lol
    if (row < 0 || row >= GRID_ROWS || col < 0 || col >= GRID_COLS)
    {
        collidingWith = 0;
        return true;
    }

    collidingWith = grid[row][col];
    return grid[row][col] != 0;
}

bool isCarColliding(float px, float py, float angle)
{
    float cx = px + CELL_SIZE / 2.0f;
    float cy = py + CELL_SIZE / 2.0f;

    float rad = (angle + 90) * 3.14159265f / 180.0f;
    float fx = cos(rad), fy = sin(rad);
    float rx = fy, ry = -fx;

    const float HALF_LEN = 24.0f;
    const float HALF_WID = 12.0f;

    float pts[6][2] = {
        {cx + fx * HALF_LEN + rx * HALF_WID, cy + fy * HALF_LEN + ry * HALF_WID},
        {cx + fx * HALF_LEN - rx * HALF_WID, cy + fy * HALF_LEN - ry * HALF_WID},
        {cx - fx * HALF_LEN + rx * HALF_WID, cy - fy * HALF_LEN + ry * HALF_WID},
        {cx - fx * HALF_LEN - rx * HALF_WID, cy - fy * HALF_LEN - ry * HALF_WID},
        {cx + fx * HALF_LEN, cy + fy * HALF_LEN},
        {cx - fx * HALF_LEN, cy - fy * HALF_LEN},
    };

    for (int i = 0; i < 6; i++)
        if (isCellSolid(pts[i][0], pts[i][1], collidingWith))
        {
            if (collidingWith != 0)
            {
                lastCollision = collidingWith;
            }
            return true;
        }

    return false;
}

void moveCar()
{
    const float reverseMaxSpeed = MAX_SPEED - 1.5f;

    if (upKeyDown && !downKeyDown)
    {
        speed += ACCELERATION;
        if (speed > MAX_SPEED)
            speed = MAX_SPEED;
    }
    else if (downKeyDown && !upKeyDown)
    {
        speed -= ACCELERATION;
        if (speed < -reverseMaxSpeed)
            speed = -reverseMaxSpeed;
    }
    else
    {
        speed *= DAMPING;
        if (fabs(speed) < 0.05f)
            speed = 0.0f;
    }

    float steerDir = (speed >= 0.0f) ? 1.0f : -1.0f;
    float newAngle = carAngle;
    if (leftKeyDown && !rightKeyDown)
        newAngle += TURN_SPEED * steerDir;
    else if (rightKeyDown && !leftKeyDown)
        newAngle -= TURN_SPEED * steerDir;

    if (!isCarColliding(posX, posY, newAngle))
        carAngle = newAngle;

    float rad = (carAngle + 90) * 3.14159265f / 180.0f;
    float dx = cos(rad) * speed;
    float dy = sin(rad) * speed;
    bool hit = false;

    if (!isCarColliding(posX + dx, posY, carAngle))
        posX += dx;
    else
        hit = true;

    if (!isCarColliding(posX, posY + dy, carAngle))
        posY += dy;
    else
        hit = true;

    if (hit)
        speed *= -0.3f;

    carX = round(posX);
    carY = round(posY);
}

// passengers
int passengerVariants[20][20] = {0};
int currentPlayer = 0;

void spawnPassengers()
{
    // passengers between 3 to 5
    int passengersCount = 3 + (rand() % 3);
    int currentPassengers = 0;

    while (currentPassengers < passengersCount)
    {
        int randX = 0 + (rand() % 20);
        int randY = 0 + (rand() % 20);

        if (grid[randX][randY] == 0)
        {
            grid[randX][randY] = 3;
            passengerVariants[randX][randY] = currentPassengers + 1;
            currentPassengers++;
        }
    }
}

int nearestRow = -1, nearestCol = -1;
float nearestDist = 0.0f;

void findNearestPassenger()
{
    float carCX = carX + CELL_SIZE / 2.0f;
    float carCY = carY + CELL_SIZE / 2.0f;

    float nearestDistanceSquared = 1e12f;

    for (int i = 0; i < GRID_ROWS; i++)
    {
        for (int j = 0; j < GRID_COLS; j++)
        {
            if (grid[i][j] != 3)
                continue;

            int passengerCX = colToXCoord(j) + CELL_SIZE / 2.0f;
            int passengerCY = rowToYCoord(i) + CELL_SIZE / 2.0f;

            float dx = passengerCX - carCX;
            float dy = passengerCY - carCY;
            // distance formula
            float distanceSquared = dx * dx + dy * dy;

            if (distanceSquared < nearestDistanceSquared)
            {
                nearestDistanceSquared = distanceSquared;
                nearestDist = sqrt(nearestDistanceSquared);
                nearestRow = i;
                nearestCol = j;
            }
        }
    }
}

void highlightNearestPassenger()
{
}

void pickPassenger()
{
    cout << "yoo";
    if (nearestDist < 100)
    {
        grid[nearestRow][nearestCol] = 0;
    }
    spaceKeyDown = false;
}

// runs every physics tick cuz we do not run wanna run this every drawing frame
void handlePassengers()
{
    findNearestPassenger();
    if (spaceKeyDown)
    {
        pickPassenger();
    }
}

void drawUI()
{
    DrawRectangle(960, 0, 320, windowHeight, colors[WHITE]);

    // score and timer area
    DrawRectangle(960, 200, 320, 370, colors[CUSTOM_BLUE]);

    // credits at the bottom
    DrawRectangle(960, 0, 320, 210, colors[BLACK]);
    DrawTextFont("assets/fonts/inter.ttf", 16, "Rush Hour", 1120 - TextWidth("assets/fonts/inter.ttf", 16, "Ben Tennyson") / 2, 100, colors[WHITE]);
}

int carUIRotation = 0;
void showCarSpinningUI()
{
    DrawSprite("assets/final/yellow-taxi.png", 1120, windowHeight - 200, carUIRotation, 0.2);
    carUIRotation += 1;
}

void showPassengerUi(int variant)
{
    switch (variant)
    {
    case 1:
        DrawSprite("assets/final/pfp-1.png", 1120, windowHeight - 150, 0, 0.3);
        DrawTextFont("assets/fonts/thin-sans.ttf", 48, "Nabeel Sadiq", 1120 - TextWidth("assets/fonts/thin-sans.ttf", 48, "Nabeel Sadiq") / 2, windowHeight - 310, colors[BLACK]);
        DrawSprite("assets/final/space-bar.png", 1070, windowHeight - 350, 0, 0.2);
        DrawTextFont("assets/fonts/inter.ttf", 24, "to pick up", 1130, windowHeight - 355, colors[BLACK]);
        break;
    case 2:
        DrawSprite("assets/final/pfp-2.png", 1120, windowHeight - 150, 0, 0.3);
        DrawTextFont("assets/fonts/thin-sans.ttf", 48, "Ben Tennyson", 1120 - TextWidth("assets/fonts/thin-sans.ttf", 48, "Ben Tennyson") / 2, windowHeight - 310, colors[BLACK]);
        DrawSprite("assets/final/space-bar.png", 1070, windowHeight - 350, 0, 0.2);
        DrawTextFont("assets/fonts/inter.ttf", 24, "to pick up", 1130, windowHeight - 355, colors[BLACK]);
        break;
    case 3:
        DrawSprite("assets/final/pfp-3.png", 1120, windowHeight - 150, 0, 0.3);
        DrawTextFont("assets/fonts/thin-sans.ttf", 48, "Muhammad Usman", 1120 - TextWidth("assets/fonts/thin-sans.ttf", 48, "Muhammad Usman") / 2, windowHeight - 310, colors[BLACK]);
        DrawSprite("assets/final/space-bar.png", 1070, windowHeight - 350, 0, 0.2);
        DrawTextFont("assets/fonts/inter.ttf", 24, "to pick up", 1130, windowHeight - 355, colors[BLACK]);
        break;
    case 4:
        DrawSprite("assets/final/pfp-4.png", 1120, windowHeight - 150, 0, 0.3);
        DrawTextFont("assets/fonts/thin-sans.ttf", 48, "Areeb Abid", 1120 - TextWidth("assets/fonts/thin-sans.ttf", 48, "Areeb Abid") / 2, windowHeight - 310, colors[BLACK]);
        DrawSprite("assets/final/space-bar.png", 1070, windowHeight - 350, 0, 0.2);
        DrawTextFont("assets/fonts/inter.ttf", 24, "to pick up", 1130, windowHeight - 355, colors[BLACK]);
        break;
    case 5:
        DrawSprite("assets/final/pfp-5.png", 1120, windowHeight - 150, 0, 0.3);
        DrawTextFont("assets/fonts/thin-sans.ttf", 48, "Afaq Amin", 1120 - TextWidth("assets/fonts/thin-sans.ttf", 48, "Afaq Amin") / 2, windowHeight - 310, colors[BLACK]);
        DrawSprite("assets/final/space-bar.png", 1070, windowHeight - 350, 0, 0.2);
        DrawTextFont("assets/fonts/inter.ttf", 24, "to pick up", 1130, windowHeight - 355, colors[BLACK]);
        break;
    default:
        DrawSprite("assets/final/pfp-1.png", 1120, windowHeight - 150, 0, 0.3);
        DrawTextFont("assets/fonts/thin-sans.ttf", 48, "Nabeel Sadiq", 1120 - TextWidth("assets/fonts/thin-sans.ttf", 48, "Nabeel Sadiq") / 2, windowHeight - 310, colors[BLACK]);
        DrawSprite("assets/final/space-bar.png", 1070, windowHeight - 350, 0, 0.2);
        DrawTextFont("assets/fonts/inter.ttf", 24, "to pick up", 1130, windowHeight - 355, colors[BLACK]);
        break;
    }
}

void drawPassenger(int row, int col, int variant)
{
    int x = colToXCoord(col);
    int y = rowToYCoord(row);

    // drawRoadPiece(x, y);

    if (row == nearestRow && col == nearestCol)
    {
        if (nearestDist < 100)
        {
            float cx = colToXCoord(col) + CELL_SIZE / 2.0f;
            float cy = rowToYCoord(row) + CELL_SIZE / 2.0f;

            DrawCircle(cx, cy, 26, colors[YELLOW]);
            showPassengerUi(variant);
        }
        else
        {
            showCarSpinningUI();
        }
    }

    switch (variant)
    {
    case 1:
        DrawSprite("assets/final/passenger-1.png", x + CELL_SIZE / 2, y + CELL_SIZE / 2, 0, 0.06);
        break;
    case 2:
        DrawSprite("assets/final/passenger-2.png", x + CELL_SIZE / 2, y + CELL_SIZE / 2, 0, 0.06);
        break;
    case 3:
        DrawSprite("assets/final/passenger-3.png", x + CELL_SIZE / 2, y + CELL_SIZE / 2, 0, 0.06);
        break;
    case 4:
        DrawSprite("assets/final/passenger-4.png", x + CELL_SIZE / 2, y + CELL_SIZE / 2, 0, 0.06);
        break;
    case 5:
        DrawSprite("assets/final/passenger-5.png", x + CELL_SIZE / 2, y + CELL_SIZE / 2, 0, 0.06);
        break;
    default:
        DrawSprite("assets/final/passenger-1.png", x + CELL_SIZE / 2, y + CELL_SIZE / 2, 0, 0.06);
        break;
    }
}

void drawPassengers()
{
    for (int i = 0; i < GRID_ROWS; i++)
    {
        for (int j = 0; j < GRID_COLS; j++)
        {
            if (grid[i][j] == 3)
            {
                drawPassenger(i, j, passengerVariants[i][j]);
            }
        }
    }
}

void debugDrawing()
{
    DrawCircle(carX, carY, 5, colors[ORANGE_RED]);
}

// ============================================================
//  moveDemoCar
//
//  Automatically bounces the car left and right across the
//  screen to demonstrate the Timer function.
//  This is just an example – you can replace it with your
//  own movement logic.
// ============================================================
// void moveDemoCar()
// {
//     if (movingLeft)
//     {
//         carX -= 10; // move left by 10 pixels
//         if (carX < 100)
//         {
//             movingLeft = false; // reverse direction at the left edge
//         }
//     }
//     else
//     {
//         carX += 10; // move right by 10 pixels
//         if (carX > 900)
//         {
//             movingLeft = true; // reverse direction at the right edge
//         }
//     }
// }

// // ============================================================
//  GameDisplay
//
//  This function is called automatically every frame to draw
//  everything on screen.
//
//  ORDER MATTERS: things drawn later appear on top of things
//  drawn earlier (like layers of paper).
//
//  To add new objects, call drawing functions from util.h here.
// ============================================================
void GameDisplay()
{

    // --- Set background color (Red, Green, Blue, Alpha) ---
    // All values are between 0.0 (dark) and 1.0 (bright).
    // Currently set to solid black.
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT); // apply the background color

    // --- Draw game objects ---

    // // A red square near the bottom center (x=400, y=20, size=40)
    // DrawSquare(400, 20, 40, colors[RED]);

    // // A green square in the middle area
    // DrawSquare(250, 250, 20, colors[GREEN]);

    // // Display the player's score in the top-left area
    // DrawString(50, 800, "Score = " + Num2Str(score), colors[MISTY_ROSE]);

    // // A triangle: three corner points, then a color
    // DrawTriangle(300, 450, // vertex 1 (x1, y1)
    //              340, 450, // vertex 2 (x2, y2)
    //              320, 490, // vertex 3 (x3, y3)
    //              colors[MISTY_ROSE]);

    // // A vertical line from (550, 50) to (550, 480) with thickness 10
    // DrawLine(550, 50, 550, 480, 10, colors[MISTY_ROSE]);

    // // Three red circles in a row (like traffic lights or lives)
    // DrawCircle(50, 670, 10, colors[RED]);
    // DrawCircle(70, 670, 10, colors[RED]);
    // DrawCircle(90, 670, 10, colors[RED]);

    // // Some rounded rectangles – (x, y, width, height, color, corner_radius)
    // DrawRoundRect(500, 200, 50, 100, colors[DARK_SEA_GREEN], 70);
    // DrawRoundRect(100, 200, 100, 50, colors[DARK_OLIVE_GREEN], 20);
    // DrawRoundRect(100, 100, 50, 100, colors[DARK_OLIVE_GREEN], 30);
    // DrawRoundRect(200, 100, 100, 50, colors[LIME_GREEN], 40);
    // DrawRoundRect(350, 100, 100, 50, colors[LIME_GREEN], 20);

    // drawing here

    // draw the grid
    drawGrid(20, 20);

    // draw the ui
    drawUI();

    // draw passengers
    drawPassengers();

    // Draw the player's car
    drawCar();

    // draw debugging stuff
    debugDrawing();

    // Show everything on screen (do not remove this line)
    glutSwapBuffers();
}

// ============================================================
//  NonPrintableKeys
//
//  Called automatically when an arrow key (or similar
//  non-letter key) is pressed.
//
//  key  -> which key was pressed (e.g. GLUT_KEY_LEFT)
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void NonPrintableKeys(int key, int x, int y)
{

    if (key == GLUT_KEY_LEFT)
    {
        leftKeyDown = true;
    }
    else if (key == GLUT_KEY_RIGHT)
    {
        rightKeyDown = true;
    }
    else if (key == GLUT_KEY_UP)
    {
        upKeyDown = true;
    }
    else if (key == GLUT_KEY_DOWN)
    {
        downKeyDown = true;
    }

    glutPostRedisplay(); // redraw the screen after the key press
}

void NonPrintableKeysUp(int key, int x, int y)
{
    if (key == GLUT_KEY_LEFT)
    {
        leftKeyDown = false;
    }
    else if (key == GLUT_KEY_RIGHT)
    {
        rightKeyDown = false;
    }
    else if (key == GLUT_KEY_UP)
    {
        upKeyDown = false;
    }
    else if (key == GLUT_KEY_DOWN)
    {
        downKeyDown = false;
    }
}

// ============================================================
//  PrintableKeys
//
//  Called automatically when a regular key (a letter, number,
//  Enter, Escape, etc.) is pressed.
//
//  key  -> ASCII code of the key pressed
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void PrintableKeys(unsigned char key, int x, int y)
{

    // Press Escape (ASCII 27) to close the game
    if (key == 27)
    {
        exit(0);
    }

    // Press 'b' or 'B' to place a bomb (placeholder – add your logic here)
    if (key == 'b' || key == 'B')
    {
        cout << "Bomb placed at (" << carX << ", " << carY << ")" << endl;
    }

    if (key == ' ')
    {
        spaceKeyDown = true;
    }

    glutPostRedisplay(); // redraw the screen after the key press
}

// when key released
// void PrintableKeysUp(unsigned char key, int x, int y)
// {
//     if (key == ' ')
//     {
//         spaceKeyDown = false;
//     }
// }

// ============================================================
//  Timer
//
//  Called automatically at a regular interval (every 100 ms
//  by default, which is about 10 times per second).
//
//  Use this function to:
//    - Move objects automatically
//    - Check for collisions
//    - Update the score
//    - Spawn enemies
//
//  Do NOT remove the glutTimerFunc call at the bottom –
//  it schedules the next Timer call.
// ============================================================
void Timer(int unused)
{

    // update logic
    moveCar();
    handlePassengers();

    // Schedule the next Timer call (100 ms = 0.1 seconds from now)
    glutTimerFunc(16, Timer, 0);

    glutPostRedisplay(); // redraw the screen after each timer tick
}

// ============================================================
//  MouseMoved
//
//  Called automatically when the mouse moves inside the window
//  WITHOUT any button being held down.
//
//  x, y -> current mouse position in window pixels
//  Note: y = 0 is the TOP of the window (opposite of drawing coords)
// ============================================================
void MouseMoved(int x, int y)
{
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Mouse at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}

// ============================================================
//  MousePressedAndMoved
//
//  Called automatically when the mouse moves inside the window
//  WITH a button held down (i.e. click-and-drag).
//
//  x, y -> current mouse position in window pixels
// ============================================================
void MousePressedAndMoved(int x, int y)
{
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Dragging at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}

// ============================================================
//  MouseClicked
//
//  Called automatically when a mouse button is pressed or
//  released inside the game window.
//
//  button -> which button: GLUT_LEFT_BUTTON or GLUT_RIGHT_BUTTON
//  state  -> GLUT_DOWN (pressed) or GLUT_UP (released)
//  x, y   -> mouse position when the click happened (pixels)
// ============================================================
void MouseClicked(int button, int state, int x, int y)
{

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        cout << "Left click at (" << x << ", " << y << ")" << endl;
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
    {
        cout << "Right click at (" << x << ", " << y << ")" << endl;
    }

    glutPostRedisplay();
}

// ============================================================
//  main
//
//  This is where the program starts.
//  It sets up the window and registers all the callback
//  functions above so the library knows which function to call
//  for drawing, key presses, mouse events, and the timer.
//
//  You generally do NOT need to change this function.
// ============================================================
int main(int argc, char *argv[])
{
    // random seed
    srand(time(nullptr));

    // custom
    initRoofVariants();
    spawnPassengers();

    InitRandomizer(); // seed the random number generator

    glutInit(&argc, argv);                                   // initialize the graphics library
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);            // use double-buffering for smooth animation
    glutInitWindowPosition(50, 50);                          // position of the window on screen
    glutInitWindowSize(windowWidth, windowHeight);           // size of the window in pixels
    glutCreateWindow("Rush Hour - Department of Computing"); // window title bar text
    SetCanvasSize(windowWidth, windowHeight);                // set up the coordinate system

    // Tell the library which functions to call for each event:
    glutDisplayFunc(GameDisplay);          // draw the scene
    glutSpecialFunc(NonPrintableKeys);     // arrow keys, F-keys, etc.
    glutSpecialUpFunc(NonPrintableKeysUp); // for when keys are released after being pressed
    glutKeyboardFunc(PrintableKeys);       // letters, numbers, Escape, etc.
    glutMouseFunc(MouseClicked);           // mouse button clicks
    glutPassiveMotionFunc(MouseMoved);     // mouse movement (no button held)
    glutMotionFunc(MousePressedAndMoved);  // mouse movement (button held down)
    glutTimerFunc(16, Timer, 0);           // start the timer (fires every 100 ms)

    // Hand control to the library – it will call our functions as needed.
    // This line never returns.
    glutMainLoop();

    return 0;
}

#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <windows.h>

// Game variables
int width = 20, height = 20;
int x, y, foodX, foodY, score;

// Snake tail positions
int tailX[100], tailY[100];
int nTail;

// Direction variable
enum direction {STOP = 0, LEFT, RIGHT, UP, DOWN};
enum direction dir;

// Game over variable
int gameOver;

// --------------------------------------------------
// Function to setup initial game values
// --------------------------------------------------
void setup()
{
    gameOver = 0;

    // Snake starting position
    x = width / 2;
    y = height / 2;

    // Random food position
    foodX = rand() % width;
    foodY = rand() % height;

    score = 0;

    dir = STOP;
}

// --------------------------------------------------
// Function to draw game screen
// --------------------------------------------------
void draw()
{
    system("cls"); // Clear console screen

    int i, j;

    // Draw top wall
    for(i = 0; i < width + 2; i++)
        printf("#");

    printf("\n");

    // Draw game area
    for(i = 0; i < height; i++)
    {
        for(j = 0; j < width; j++)
        {
            // Left wall
            if(j == 0)
                printf("#");

            // Snake head
            if(i == y && j == x)
                printf("O");

            // Food
            else if(i == foodY && j == foodX)
                printf("F");

            else
            {
                int print = 0;

                // Snake tail
                for(int k = 0; k < nTail; k++)
                {
                    if(tailX[k] == j && tailY[k] == i)
                    {
                        printf("o");
                        print = 1;
                    }
                }

                if(!print)
                    printf(" ");
            }

            // Right wall
            if(j == width - 1)
                printf("#");
        }

        printf("\n");
    }

    // Draw bottom wall
    for(i = 0; i < width + 2; i++)
        printf("#");

    printf("\n");

    // Display score
    printf("Score = %d\n", score);

    printf("Use W A S D keys to move snake\n");
}

// --------------------------------------------------
// Function for keyboard input
// --------------------------------------------------
void input()
{
    // Detect key press
    if(kbhit())
    {
        switch(getch())
        {
            case 'a':
                dir = LEFT;
                break;

            case 'd':
                dir = RIGHT;
                break;

            case 'w':
                dir = UP;
                break;

            case 's':
                dir = DOWN;
                break;

            case 'x':
                gameOver = 1;
                break;
        }
    }
}

// --------------------------------------------------
// Function for game logic
// --------------------------------------------------
void logic()
{
    int prevX = tailX[0];
    int prevY = tailY[0];

    int prev2X, prev2Y;

    tailX[0] = x;
    tailY[0] = y;

    // Move tail
    for(int i = 1; i < nTail; i++)
    {
        prev2X = tailX[i];
        prev2Y = tailY[i];

        tailX[i] = prevX;
        tailY[i] = prevY;

        prevX = prev2X;
        prevY = prev2Y;
    }

    // Move snake head
    switch(dir)
    {
        case LEFT:
            x--;
            break;

        case RIGHT:
            x++;
            break;

        case UP:
            y--;
            break;

        case DOWN:
            y++;
            break;

        default:
            break;
    }

    // Collision with wall
    if(x >= width || x < 0 || y >= height || y < 0)
        gameOver = 1;

    // Collision with tail
    for(int i = 0; i < nTail; i++)
    {
        if(tailX[i] == x && tailY[i] == y)
            gameOver = 1;
    }

    // Food eaten
    if(x == foodX && y == foodY)
    {
        score += 10;

        // Generate new food
        foodX = rand() % width;
        foodY = rand() % height;

        // Increase tail length
        nTail++;
    }
}

// --------------------------------------------------
// Main Function
// --------------------------------------------------
int main()
{
    setup();

    // Game loop
    while(!gameOver)
    {
        draw();
        input();
        logic();

        // Delay for smooth movement
        Sleep(100);
    }

    printf("\nGame Over!");
    printf("\nFinal Score = %d\n", score);

    return 0;
}
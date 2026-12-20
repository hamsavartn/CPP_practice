#include <stdio.h>
#include <string.h> // Added for memcpy
#include <windows.h>

#define ROWS 20
#define COLS 40

// Hides the blinking console cursor for cleaner animation
void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

// Moves the console cursor back to the top-left to prevent screen flicker
void resetCursor() {
    COORD cursorPosition = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPosition);
}

// Prints the current state of the grid using a line buffer to stop stuttering
void printGrid(int grid[ROWS][COLS]) {
    resetCursor();
    char line[COLS + 1];
    line[COLS] = '\0';

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            line[j] = grid[i][j] ? 'O' : '.';
        }
        printf("%s\n", line);
    }
}

// Counts neighbors with edge wrap-around so the glider doesn't get trapped
int countNeighbors(int grid[ROWS][COLS], int r, int c) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int nr = (r + i + ROWS) % ROWS;
            int nc = (c + j + COLS) % COLS;
            count += grid[nr][nc];
        }
    }
    return count;
}

// Applies Conway's 4 rules to create the next generation
void updateGrid(int grid[ROWS][COLS]) {
    int nextGrid[ROWS][COLS] = {0};

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == 1 && (neighbors == 2 || neighbors == 3)) {
                nextGrid[i][j] = 1; // Stays alive
            } else if (grid[i][j] == 0 && neighbors == 3) {
                nextGrid[i][j] = 1; // Reproduction
            } else {
                nextGrid[i][j] = 0; // Dies
            }
        }
    }

    // Fast copy of the new generation back to the main grid
    memcpy(grid, nextGrid, sizeof(nextGrid));
}

int main() {
    int grid[ROWS][COLS] = {0};

    // Seed a "Glider" pattern near the top-left
    grid[1][2] = 1;
    grid[2][3] = 1;
    grid[3][1] = 1;
    grid[3][2] = 1;
    grid[3][3] = 1;

    system("cls"); // Clear the terminal once at the start
    hideCursor();  // Hide cursor before starting the loop

    // Run for 100 generations
    for (int gen = 0; gen < 100; gen++) {
        printGrid(grid);
        printf("Generation: %d\n", gen + 1);
        updateGrid(grid);
        Sleep(100); // Pause for 100 milliseconds
    }

    return 0;
}

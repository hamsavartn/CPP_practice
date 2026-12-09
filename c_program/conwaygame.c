#include <stdio.h>
#include <windows.h>
#define ROWS 20
#define COLS 40
void resetCursor() {
    COORD cursorPosition = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPosition);
}

void printGrid(int grid[ROWS][COLS]) {
    resetCursor();
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf(grid[i][j] ? "O" : ".");
        }
        printf("\n");
    }
}

int countNeighbors(int grid[ROWS][COLS], int r, int c) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int nr = r + i;
            int nc = c + j;
            if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS) {
                count += grid[nr][nc];
            }
        }
    }
    return count;
}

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

    // Copy the new generation back to the main grid
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = nextGrid[i][j];
        }
    }
}

int main() {
    int grid[ROWS][COLS] = {0};

    grid[1][2] = 1;
    grid[2][3] = 1;
    grid[3][1] = 1;
    grid[3][2] = 1;
    grid[3][3] = 1;

    system("cls"); // Clear the terminal once at the start

    for (int gen = 0; gen < 100; gen++) {
        printGrid(grid);
        printf("Generation: %d\n", gen + 1);
        updateGrid(grid);
        Sleep(100); // Pause for 100 milliseconds
    }

    return 0;
}

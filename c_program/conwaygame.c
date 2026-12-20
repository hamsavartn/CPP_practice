#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define ROWS 22
#define COLS 50

// Enables ANSI escape codes in Windows Command Prompt / PowerShell
void setupConsole() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    CONSOLE_CURSOR_INFO info = {100, FALSE};
    SetConsoleCursorInfo(hOut, &info);
}

void resetCursor() {
    COORD cursorPosition = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPosition);
}

// Spawns a Glider at a given top-left offset
void spawnGlider(int grid[ROWS][COLS], int r, int c) {
    int pattern[3][3] = {
        {0, 1, 0},
        {0, 0, 1},
        {1, 1, 1}
    };
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            grid[(r + i) % ROWS][(c + j) % COLS] = pattern[i][j];
        }
    }
}

// Spawns a Gosper Glider Gun (infinite glider factory)
void spawnGliderGun(int grid[ROWS][COLS]) {
    memset(grid, 0, sizeof(int) * ROWS * COLS);
    int coords[][2] = {
        {5,1},{5,2},{6,1},{6,2},
        {5,11},{6,11},{7,11},{4,12},{8,12},{3,13},{9,13},{3,14},{9,14},
        {6,15},{4,16},{8,16},{5,17},{6,17},{7,17},{6,18},
        {3,21},{4,21},{5,21},{3,22},{4,22},{5,22},{2,23},{6,23},
        {1,25},{2,25},{6,25},{7,25},
        {3,35},{4,35},{3,36},{4,36}
    };
    int count = sizeof(coords) / sizeof(coords[0]);
    for (int i = 0; i < count; i++) {
        if (coords[i][0] < ROWS && coords[i][1] < COLS) {
            grid[coords[i][0]][coords[i][1]] = 1;
        }
    }
}

// Fills ~25% of the grid randomly
void randomizeGrid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = (rand() % 4 == 0) ? 1 : 0;
        }
    }
}

int countNeighbors(int grid[ROWS][COLS], int r, int c) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int nr = (r + i + ROWS) % ROWS;
            int nc = (c + j + COLS) % COLS;
            if (grid[nr][nc] > 0) count++; // Any age > 0 counts as alive
        }
    }
    return count;
}

// Returns number of changed cells to detect static/extinct states
int updateGrid(int grid[ROWS][COLS]) {
    int nextGrid[ROWS][COLS] = {0};
    int changes = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = countNeighbors(grid, i, j);
            int alive = (grid[i][j] > 0);

            if (alive && (neighbors == 2 || neighbors == 3)) {
                nextGrid[i][j] = grid[i][j] + 1; // Increment age
            } else if (!alive && neighbors == 3) {
                nextGrid[i][j] = 1; // Newborn cell
                changes++;
            } else {
                nextGrid[i][j] = 0;
                if (alive) changes++;
            }
        }
    }

    memcpy(grid, nextGrid, sizeof(nextGrid));
    return changes;
}

void printGrid(int grid[ROWS][COLS], int gen, int delayMs, int paused, int staticFrames) {
    resetCursor();
    int population = 0;

    // Top border
    printf("\033[90m+");
    for (int j = 0; j < COLS; j++) printf("-");
    printf("+\033[0m\n");

    for (int i = 0; i < ROWS; i++) {
        printf("\033[90m|\033[0m");
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("\033[92mO\033[0m"); // Bright green: newborn
                population++;
            } else if (grid[i][j] > 1) {
                printf("\033[96m@\033[0m"); // Cyan: mature survivor
                population++;
            } else {
                printf("\033[90m.\033[0m"); // Dark gray: empty
            }
        }
        printf("\033[90m|\033[0m\n");
    }

    // Bottom border
    printf("\033[90m+");
    for (int j = 0; j < COLS; j++) printf("-");
    printf("+\033[0m\n");

    // Status & controls bar
    const char *status = paused ? "\033[93m[PAUSED]\033[0m" :
                         (population == 0) ? "\033[91m[EXTINCT]\033[0m" :
                         (staticFrames > 5) ? "\033[95m[STABLE]\033[0m" : "\033[92m[RUNNING]\033[0m";

    printf("Gen: %-5d | Pop: %-4d | Speed: %3dms | %s      \n", gen, population, delayMs, status);
    printf("Keys: [SPACE] Pause  [R] Random  [G] Glider Gun  [+/-] Speed  [Q] Quit\n");
}

int main() {
    srand((unsigned int)time(NULL));
    int grid[ROWS][COLS] = {0};

    // Start with the classic Gosper Glider Gun
    spawnGliderGun(grid);

    system("cls");
    setupConsole();

    int gen = 0;
    int delayMs = 80;
    int paused = 0;
    int staticFrames = 0;

    while (1) {
        // Handle non-blocking keyboard input
        if (_kbhit()) {
            char ch = _getch();
            if (ch == ' ') paused = !paused;
            else if (ch == 'r' || ch == 'R') { randomizeGrid(grid); gen = 0; staticFrames = 0; }
            else if (ch == 'g' || ch == 'G') { spawnGliderGun(grid); gen = 0; staticFrames = 0; }
            else if (ch == '+' || ch == '=') { if (delayMs > 10) delayMs -= 10; }
            else if (ch == '-' || ch == '_') { if (delayMs < 500) delayMs += 10; }
            else if (ch == 'q' || ch == 'Q') break;
        }

        printGrid(grid, gen, delayMs, paused, staticFrames);

        if (!paused) {
            int changes = updateGrid(grid);
            staticFrames = (changes == 0) ? staticFrames + 1 : 0;
            gen++;
        }

        Sleep(delayMs);
    }

    return 0;
}

#include <stdio.h> 
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define EMPTY '.'
#define WALL  '#'
#define PLAYER '@'
#define INTEL  'I'
#define LIFE   'L'
#define EXIT   'X'

typedef struct {
    int row;
    int col;
    int lives;
    int intel;
    int active;
} Player;

int exitRow, exitCol;   

//Functions
char** initializeMap(int n, Player *p);
void displayMap(char **map, int n);
char acceptInput();
int validateMove(char **map, int n, Player *p, char move);
void updatePlayer(char **map, int n, Player *p, char move);
int checkWin(Player *p);
void logToFile(char **map, int n, Player *p, char move);

int main() {
    int n;
    Player player;
    char move;
    char **map;

    srand(time(NULL));

    printf("Enter grid size (5 - 15): ");
    scanf("%d", &n);

    if (n < 5 || n > 15) {
        printf("Invalid grid size.\n");
        return 0;
    }

    player.lives = 3;
    player.intel = 0;
    player.active = 1;

    map = initializeMap(n, &player);

    while (player.active) {
        displayMap(map, n);

        printf("Lives: %d | Intel: %d\n", player.lives, player.intel);
        printf("Move (W/A/S/D/Q): ");
        move = acceptInput();

        if (move == 'Q') {
            printf("You quit the game.\n");
            break;
        }

        if (validateMove(map, n, &player, move)) {
            updatePlayer(map, n, &player, move);
        } else {
            player.lives--;
            printf("Invalid move! Life lost.\n");
        }

        logToFile(map, n, &player, move);

        if (checkWin(&player)) {
            break;
        }

        if (player.lives <= 0) {
            printf("Game Over! No lives left.\n");
            break;
        }
    }

    return 0;
}

//FUNCTIONS

char** initializeMap(int n, Player *p) {
    int i, j;
    char **map;

    map = (char **)malloc(n * sizeof(char *));
    for (i = 0; i < n; i++) {
        map[i] = (char *)malloc(n * sizeof(char));
    }

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            map[i][j] = EMPTY;
        }
    }

    int r, c;

    // Place player
    do {
        r = rand() % n;
        c = rand() % n;
    } while (map[r][c] != EMPTY);

    map[r][c] = PLAYER;
    p->row = r;
    p->col = c;

    // Place 3 Intel
    for (i = 0; i < 3; i++) {
        do {
            r = rand() % n;
            c = rand() % n;
        } while (map[r][c] != EMPTY);
        map[r][c] = INTEL;
    }

    // Place 2 Lives
    for (i = 0; i < 2; i++) {
        do {
            r = rand() % n;
            c = rand() % n;
        } while (map[r][c] != EMPTY);
        map[r][c] = LIFE;
    }

    // Place Extraction point
    do {
        r = rand() % n;
        c = rand() % n;
    } while (map[r][c] != EMPTY);

    map[r][c] = EXIT;
    exitRow = r;
    exitCol = c;

    // Place Walls 
    int wallCount = (n * n) / 10;

    for (i = 0; i < wallCount; i++) {
        do {
            r = rand() % n;
            c = rand() % n;
        } while (
            map[r][c] != EMPTY ||
            (abs(r - p->row) <= 1 && abs(c - p->col) <= 1)
        );

        map[r][c] = WALL;
    }

    return map;
}

void displayMap(char **map, int n) {
    int i, j;

    system("clear");

    printf("\n===== SPYNET MAP =====\n\n");

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }

    printf("\n");
}

char acceptInput() {
    char ch;
    scanf(" %c", &ch);
    return toupper(ch);
}

int validateMove(char **map, int n, Player *p, char move) {
    int newRow = p->row;
    int newCol = p->col;

    if (move == 'W') newRow--;
    else if (move == 'S') newRow++;
    else if (move == 'A') newCol--;
    else if (move == 'D') newCol++;
    else return 0;

    if (newRow < 0 || newRow >= n || newCol < 0 || newCol >= n)
        return 0;

    if (map[newRow][newCol] == WALL)
        return 0;

    return 1;
}

void updatePlayer(char **map, int n, Player *p, char move) {
    int newRow = p->row;
    int newCol = p->col;

    if (move == 'W') newRow--;
    else if (move == 'S') newRow++;
    else if (move == 'A') newCol--;
    else if (move == 'D') newCol++;

    if (map[newRow][newCol] == INTEL) {
        p->intel++;
        printf("Intel collected!\n");
    }
    else if (map[newRow][newCol] == LIFE) {
        p->lives++;
        printf("Life collected!\n");
    }

    map[p->row][p->col] = EMPTY;

    p->row = newRow;
    p->col = newCol;
    map[newRow][newCol] = PLAYER;
}

int checkWin(Player *p) {

    if (p->row == exitRow && p->col == exitCol) {

        if (p->intel == 3) {
            printf("\nMission Success! All intel collected and extraction reached.\n");
        }
        else {
            printf("\nMission Failed! Extraction reached without enough intel.\n");
        }

        return 1;
    }

    return 0;
}

void logToFile(char **map, int n, Player *p, char move) {
    FILE *fp = fopen("game_log.txt", "a");

    if (fp == NULL) return;

    fprintf(fp, "\nMove: %c\n", move);
    fprintf(fp, "Player Position: (%d, %d)\n", p->row, p->col);
    fprintf(fp, "Lives: %d | Intel: %d\n", p->lives, p->intel);
    fprintf(fp, "Grid State:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fprintf(fp, "%c ", map[i][j]);
        }
        fprintf(fp, "\n");
    }

    fprintf(fp, "-----------------------\n");
    fclose(fp);
}




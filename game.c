#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN 5
#define MAX 15

typedef struct {
    int x, y;
    int lives;
    int intel;
    int active;
} Player;

char** createGrid(int n);
void freeGrid(char **grid, int n);
void initializeMap(char **grid, int n, Player *p);
void displayMap(char **grid, int n);
void logMap(FILE *fp, char **grid, int n, Player *p);
int validateMove(char move, Player *p, char **grid, int n);
void updatePlayer(char move, Player *p, char **grid);
int checkWin(Player *p, char **grid);


int main() {
    int n;
    srand(time(NULL));

    printf("Enter grid size (5 - 15): ");
    scanf("%d", &n);

    if (n < MIN || n > MAX) {
        printf("Invalid grid size!\n");
        return 1;
    }

    char **grid = createGrid(n);

    Player player;
    player.lives = 3;
    player.intel = 0;
    player.active = 1;

    initializeMap(grid, n, &player);

    FILE *logFile = fopen("game_log.txt", "w");

    while (player.active) {
        displayMap(grid, n);

        printf("Lives: %d | Intel: %d/3\n", player.lives, player.intel);
        printf("Move (W/A/S/D) or Q to quit: ");

        char move;
        scanf(" %c", &move);

        if (move == 'Q' || move == 'q') {
            printf("You quit the game.\n");
            break;
        }

        if (!validateMove(move, &player, grid, n)) {
            printf("Invalid move! Life lost.\n");
            player.lives--;
        } else {
            updatePlayer(move, &player, grid);
        }

        logMap(logFile, grid, n, &player);

        if (player.lives <= 0) {
            printf("You lost! No lives left.\n");
            break;
        }

        if (checkWin(&player, grid)) {
            displayMap(grid, n);
            printf(" You WIN! Mission successful!\n");
            break;
        }
    }

    fclose(logFile);
    freeGrid(grid, n);
    return 0;
}


char** createGrid(int n) {
    char **grid = malloc(n * sizeof(char*));
    for (int i = 0; i < n; i++) {
        grid[i] = malloc(n * sizeof(char));
    }
    return grid;
}

void freeGrid(char **grid, int n) {
    for (int i = 0; i < n; i++)
        free(grid[i]);
    free(grid);
}

void initializeMap(char **grid, int n, Player *p) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            grid[i][j] = '.';

    int placed = 0;

    /* Player */
    while (1) {
        int x = rand() % n;
        int y = rand() % n;
        if (grid[x][y] == '.') {
            grid[x][y] = '@';
            p->x = x;
            p->y = y;
            break;
        }
    }

    /* Intel (3) */
    while (placed < 3) {
        int x = rand() % n;
        int y = rand() % n;
        if (grid[x][y] == '.') {
            grid[x][y] = 'I';
            placed++;
        }
    }

    /* Lives (2) */
    placed = 0;
    while (placed < 2) {
        int x = rand() % n;
        int y = rand() % n;
        if (grid[x][y] == '.') {
            grid[x][y] = 'L';
            placed++;
        }
    }

    /* Walls */
    for (int i = 0; i < n; i++) {
        int x = rand() % n;
        int y = rand() % n;
        if (grid[x][y] == '.')
            grid[x][y] = '#';
    }

    /* Extraction */
    while (1) {
        int x = rand() % n;
        int y = rand() % n;
        if (grid[x][y] == '.') {
            grid[x][y] = 'X';
            break;
        }
    }
}

void displayMap(char **grid, int n) {
    printf("\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%c ", grid[i][j]);
        printf("\n");
    }
    printf("\n");
}

void logMap(FILE *fp, char **grid, int n, Player *p) {
    fprintf(fp, "Lives: %d  Intel: %d\n", p->lives, p->intel);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            fprintf(fp, "%c ", grid[i][j]);
        fprintf(fp, "\n");
    }
    fprintf(fp, "----------------------\n");
}

int validateMove(char move, Player *p, char **grid, int n) {
    int nx = p->x, ny = p->y;

    if (move == 'W' || move == 'w') nx--;
    else if (move == 'S' || move == 's') nx++;
    else if (move == 'A' || move == 'a') ny--;
    else if (move == 'D' || move == 'd') ny++;
    else return 0;

    if (nx < 0 || nx >= n || ny < 0 || ny >= n)
        return 0;

    if (grid[nx][ny] == '#')
        return 0;

    return 1;
}

void updatePlayer(char move, Player *p, char **grid) {
    int nx = p->x, ny = p->y;

    if (move == 'W' || move == 'w') nx--;
    else if (move == 'S' || move == 's') nx++;
    else if (move == 'A' || move == 'a') ny--;
    else if (move == 'D' || move == 'd') ny++;

    if (grid[nx][ny] == 'I') p->intel++;
    if (grid[nx][ny] == 'L') p->lives++;

    grid[p->x][p->y] = '.';
    grid[nx][ny] = '@';

    p->x = nx;
    p->y = ny;
}

int checkWin(Player *p, char **grid) {
    if (grid[p->x][p->y] == 'X' && p->intel == 3)
        return 1;
    if (grid[p->x][p->y] == 'X' && p->intel < 3) {
        printf("Reached extraction without all intel! Eliminated.\n");
        p->lives = 0;
    }
    return 0;
}


#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_GRID 5
#define MAX_GRID 15
#define MAX_PLAYERS 3

#define EMPTY '.'
#define WALL  '#'
#define INTEL 'I'
#define LIFE  'L'
#define EXIT  'X'

typedef struct {
    int x, y;
    int lives;
    int intel;
    int active;
    char symbol;
} Player;

typedef struct {
    char **grid;
    int size;
    int playerCount;
    Player players[MAX_PLAYERS];
    FILE *logFile;
} Game;

/* ---------- Function Prototypes ---------- */
Game* create_game(int size, int playerCount);
void initialize_grid(Game *game);
void place_players(Game *game);
void place_items(Game *game);
void display_game(Game *game);
char get_input();
int validate_move(Game *game, int pIndex, char move);
void move_player(Game *game, int pIndex, char move);
int check_win(Game *game, int pIndex);
int count_active(Game *game);
int next_active_player(Game *game, int current);
void log_state(Game *game, int current, char move);
void free_game(Game *game);

/* ---------- MAIN ---------- */

int main() {
    int size, players;

    srand(time(NULL));

    do {
        printf("Enter grid size (5-15): ");
        scanf("%d", &size);
    } while (size < MIN_GRID || size > MAX_GRID);

    do {
        printf("Enter number of players (1-3): ");
        scanf("%d", &players);
    } while (players < 1 || players > 3);

    Game *game = create_game(size, players);

    int current = 0;

    while (1) {

        if (!game->players[current].active) {
            current = next_active_player(game, current);
            continue;
        }

        display_game(game);

        printf("\nPlayer %c Turn | Lives: %d | Intel: %d\n",
               game->players[current].symbol,
               game->players[current].lives,
               game->players[current].intel);

        char move = get_input();

        if (move == 'Q' || move == 'q') {
            game->players[current].active = 0;
            printf("Player %c quit.\n", game->players[current].symbol);
        }
        else if (!validate_move(game, current, move)) {
            printf("Invalid move! Life lost.\n");
            game->players[current].lives--;

            if (game->players[current].lives <= 0) {
                game->players[current].active = 0;
                printf("Player %c eliminated.\n", game->players[current].symbol);
            }
        }
        else {
            move_player(game, current, move);

            if (check_win(game, current)) {
                display_game(game);
                printf("\n🏆 Player %c WINS!\n", game->players[current].symbol);
                break;
            }
        }

        log_state(game, current, move);

        int active = count_active(game);
        if (active == 1) {
            for (int i = 0; i < game->playerCount; i++)
                if (game->players[i].active)
                    printf("\n🏆 Player %c wins (only survivor)!\n", game->players[i].symbol);
            break;
        }

        if (active == 0) {
            printf("\nAll players eliminated. Game Over.\n");
            break;
        }

        current = next_active_player(game, current);
    }

    free_game(game);
    return 0;
}

/* ---------- FUNCTIONS ---------- */

Game* create_game(int size, int playerCount) {
    Game *game = malloc(sizeof(Game));
    game->size = size;
    game->playerCount = playerCount;

    game->grid = malloc(size * sizeof(char*));
    for (int i = 0; i < size; i++)
        game->grid[i] = malloc(size * sizeof(char));

    initialize_grid(game);
    place_players(game);
    place_items(game);

    game->logFile = fopen("spynet_log.txt", "w");

    return game;
}

void initialize_grid(Game *game) {
    for (int i = 0; i < game->size; i++)
        for (int j = 0; j < game->size; j++)
            game->grid[i][j] = EMPTY;
}

void place_players(Game *game) {
    char symbols[3] = {'@', '&', '$'};

    for (int i = 0; i < game->playerCount; i++) {
        game->players[i].lives = 3;
        game->players[i].intel = 0;
        game->players[i].active = 1;
        game->players[i].symbol = symbols[i];

        while (1) {
            int x = rand() % game->size;
            int y = rand() % game->size;
            if (game->grid[x][y] == EMPTY) {
                game->grid[x][y] = symbols[i];
                game->players[i].x = x;
                game->players[i].y = y;
                break;
            }
        }
    }
}

void place_items(Game *game) {
    int placed = 0;

    /* Intel */
    while (placed < 3) {
        int x = rand() % game->size;
        int y = rand() % game->size;
        if (game->grid[x][y] == EMPTY) {
            game->grid[x][y] = INTEL;
            placed++;
        }
    }

    /* Lives */
    placed = 0;
    while (placed < 2) {
        int x = rand() % game->size;
        int y = rand() % game->size;
        if (game->grid[x][y] == EMPTY) {
            game->grid[x][y] = LIFE;
            placed++;
        }
    }

    /* Walls */
    for (int i = 0; i < game->size; i++) {
        int x = rand() % game->size;
        int y = rand() % game->size;
        if (game->grid[x][y] == EMPTY)
            game->grid[x][y] = WALL;
    }

    /* Exit */
    while (1) {
        int x = rand() % game->size;
        int y = rand() % game->size;
        if (game->grid[x][y] == EMPTY) {
            game->grid[x][y] = EXIT;
            break;
        }
    }
}

void display_game(Game *game) {
    printf("\n");
    for (int i = 0; i < game->size; i++) {
        for (int j = 0; j < game->size; j++)
            printf("%c ", game->grid[i][j]);
        printf("\n");
    }
}

char get_input() {
    char c;
    printf("\nMove (W/A/S/D, Q=Quit): ");
    scanf(" %c", &c);
    return c;
}

int validate_move(Game *game, int pIndex, char move) {
    int nx = game->players[pIndex].x;
    int ny = game->players[pIndex].y;

    if (move == 'W' || move == 'w') nx--;
    else if (move == 'S' || move == 's') nx++;
    else if (move == 'A' || move == 'a') ny--;
    else if (move == 'D' || move == 'd') ny++;
    else return 0;

    if (nx < 0 || nx >= game->size || ny < 0 || ny >= game->size)
        return 0;

    if (game->grid[nx][ny] == WALL)
        return 0;

    return 1;
}

void move_player(Game *game, int pIndex, char move) {
    Player *p = &game->players[pIndex];
    int nx = p->x, ny = p->y;

    if (move == 'W' || move == 'w') nx--;
    else if (move == 'S' || move == 's') nx++;
    else if (move == 'A' || move == 'a') ny--;
    else if (move == 'D' || move == 'd') ny++;

    if (game->grid[nx][ny] == INTEL) p->intel++;
    if (game->grid[nx][ny] == LIFE)  p->lives++;

    game->grid[p->x][p->y] = EMPTY;
    game->grid[nx][ny] = p->symbol;

    p->x = nx;
    p->y = ny;
}

int check_win(Game *game, int pIndex) {
    Player *p = &game->players[pIndex];
    if (game->grid[p->x][p->y] == EXIT && p->intel >= 3)
        return 1;
    return 0;
}

int count_active(Game *game) {
    int count = 0;
    for (int i = 0; i < game->playerCount; i++)
        if (game->players[i].active) count++;
    return count;
}

int next_active_player(Game *game, int current) {
    int next = (current + 1) % game->playerCount;
    while (!game->players[next].active)
        next = (next + 1) % game->playerCount;
    return next;
}

void log_state(Game *game, int current, char move) {
    if (!game->logFile) return;

    fprintf(game->logFile, "Move: %c | Player: %c\n",
            move, game->players[current].symbol);

    for (int i = 0; i < game->size; i++) {
        for (int j = 0; j < game->size; j++)
            fprintf(game->logFile, "%c ", game->grid[i][j]);
        fprintf(game->logFile, "\n");
    }
    fprintf(game->logFile, "---------------------\n");
    fflush(game->logFile);
}

void free_game(Game *game) {
    for (int i = 0; i < game->size; i++)
        free(game->grid[i]);
    free(game->grid);

    if (game->logFile)
        fclose(game->logFile);

    free(game);
}


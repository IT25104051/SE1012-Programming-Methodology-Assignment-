#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define EMPTY '.'
#define WALL  '#'
#define INTEL 'I'
#define LIFE  'L'
#define EXIT  'X'
#define PLAYER_SYMBOL '@'

typedef struct {
    int row;
    int col;
    int lives;
    int intel;
    int active;
} Player;

//extraction point
int exitRow, exitCol;

//functions
char** initializeMap(int n, Player *player);
void displayMap(char **map, int n);
char acceptInput();
int validateMove(char **map, int n, Player *p, char move);
void updatePlayer(char **map, Player *p, char move);
int checkWin(Player *p);
void logToFile(char **map, int n, Player *p, char move);

int main() {

    int n;
    char **map;
    Player player;
    char move;

    srand(time(NULL));

    player.lives  = 3;
    player.intel  = 0;
    player.active = 1;

    //grid size
    printf("Enter grid size (5–15): ");
    scanf("%d", &n);

    if(n < 5 || n > 15){
        printf("Invalid size!\n");
        return 0;
    }

    map = initializeMap(n, &player);

   
    while(player.active){

        displayMap(map, n);

        printf("\nPlayer (@): Lives=%d  Intel=%d\n",
               player.lives, player.intel);

        printf("Move (W/A/S/D/Q): ");
        move = acceptInput();

        if(move == 'Q'){
            printf("You quit the mission.\n");
            break;
        }
        else if(validateMove(map, n, &player, move)){
            updatePlayer(map, &player, move);
        }
        else{
            player.lives--;
            printf("Invalid move,Life lost.\n");

            if(player.lives <= 0){
                printf("Mission Failed and  No lives remaining.\n");
                break;
            }
        }

        logToFile(map, n, &player, move);

        //win
        if(checkWin(&player)){
            printf("\nyou have won the mission.\n");
            break;
        }
    }

    return 0;
}


// initialize Map 
char** initializeMap(int n, Player *player){

    char **map = malloc(n * sizeof(char*));
    for(int i=0;i<n;i++)
        map[i] = malloc(n * sizeof(char));

    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++)
            map[i][j] = EMPTY;

    int r,c;

    // player starting place
    do{
        r = rand() % n;
        c = rand() % n;
    }while(map[r][c] != EMPTY);

    map[r][c] = PLAYER_SYMBOL;
    player->row = r;
    player->col = c;

    //intel locations
    for(int i=0;i<3;i++){
        do{
            r = rand() % n;
            c = rand() % n;
        }while(map[r][c] != EMPTY);
        map[r][c] = INTEL;
    }

    //lives locations
    for(int i=0;i<2;i++){
        do{
            r = rand() % n;
            c = rand() % n;
        }while(map[r][c] != EMPTY);
        map[r][c] = LIFE;
    }

    //extraction location
    do{
        r = rand() % n;
        c = rand() % n;
    }while(map[r][c] != EMPTY);

    map[r][c] = EXIT;
    exitRow = r;
    exitCol = c;

    //wall locations
    int wallCount = (n*n)/10;
    for(int i=0;i<wallCount;i++){
        do{
            r = rand() % n;
            c = rand() % n;
        }while(map[r][c] != EMPTY);
        map[r][c] = WALL;
    }

    return map;
}

//map
void displayMap(char **map, int n){
    system("clear");
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++)
            printf("%c ", map[i][j]);
        printf("\n");
    }
}

// input 
char acceptInput(){
    char ch;
    scanf(" %c", &ch);
    return toupper(ch);
}

//validate move
int validateMove(char **map, int n, Player *p, char move){

    int r = p->row;
    int c = p->col;

    if(move == 'W') r--;
    else if(move == 'S') r++;
    else if(move == 'A') c--;
    else if(move == 'D') c++;
    else return 0;

    if(r < 0 || r >= n || c < 0 || c >= n)
        return 0;

    if(map[r][c] == WALL)
        return 0;

    return 1;
}

//player status
void updatePlayer(char **map, Player *p, char move){

    int r = p->row;
    int c = p->col;

    if(move == 'W') r--;
    else if(move == 'S') r++;
    else if(move == 'A') c--;
    else if(move == 'D') c++;

    if(map[r][c] == INTEL) p->intel++;
    if(map[r][c] == LIFE)  p->lives++;

    if(p->row == exitRow && p->col == exitCol)
        map[p->row][p->col] = EXIT;
    else
        map[p->row][p->col] = EMPTY;

    p->row = r;
    p->col = c;
    map[r][c] = PLAYER_SYMBOL;
}

//win check
int checkWin(Player *p){
    return (p->row == exitRow &&
            p->col == exitCol &&
            p->intel == 3);
}

//file log
void logToFile(char **map, int n, Player *p, char move){

    FILE *fp = fopen("game_log.txt", "a");
    if(fp == NULL) return;

    fprintf(fp,
       "Move:%c Pos:(%d,%d) Lives:%d Intel:%d\n",
        move, p->row, p->col, p->lives, p->intel);

    fclose(fp);
}



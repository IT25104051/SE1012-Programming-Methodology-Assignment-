#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define EMPTY '.'
#define WALL  '#'
#define INTEL 'I'
#define LIFE  'L'
#define EXIT  'X'

#define PLAYER_COUNT 2

char symbols[PLAYER_COUNT] = {'@', '&'};

typedef struct {
    int row;
    int col;
    int lives;
    int intel;
    int active;
} Player;

int exitRow, exitCol;

//functions
char** initializeMap(int n, Player players[]);
void displayMap(char **map, int n);
char acceptInput();
char getComputerMove(char **map, int n, Player *p);
int validateMove(char **map, int n, Player *p, char move);
void updatePlayer(char **map, Player *p, char move, char symbol);
int checkWin(Player *p);
void logToFile(char **map, int n, Player *p, char move, int playerNo);

int main() {

    int n;
    char **map;
    Player players[PLAYER_COUNT];
    int currentPlayer = 0;
    char move;

    int isComputer[PLAYER_COUNT] = {0,0};
    int option;

    srand(time(NULL));
    
    //mode
    printf("1 - Human vs Human\n");
    printf("2 - Human vs Computer\n");
    printf("Select mode: ");
    scanf("%d", &option);

    if(option == 2)
        isComputer[1] = 1;

    for(int i=0;i<PLAYER_COUNT;i++){
        players[i].lives = 3;
        players[i].intel = 0;
        players[i].active = 1;
    }

    printf("Enter grid size (5–15): ");
    scanf("%d",&n);

    if(n<5 || n>15){
        printf("Invalid size!\n");
        return 0;
    }

    map = initializeMap(n, players);

  
    while(1){

        //skip inactive player
        int tries = 0;
        while(!players[currentPlayer].active && tries < PLAYER_COUNT){
            currentPlayer = (currentPlayer + 1) % PLAYER_COUNT;
            tries++;
        }

        //number of active players 
        int activeCount = 0, lastActive = -1;
        for(int i=0;i<PLAYER_COUNT;i++){
            if(players[i].active){
                activeCount++;
                lastActive = i;
            }
        }

        if(activeCount == 0){
            printf("\nAll players inactive. Game over.\n");
            break;
        }

        if(activeCount == 1){
            printf("\nPlayer %d wins automatically\n", lastActive+1);
            break;
        }

        displayMap(map,n);
        
	//player status
        printf("\n PLAYER STATUS\n");
        for(int i=0;i<PLAYER_COUNT;i++){
            if(players[i].active)
                printf("Player %d (%c): Lives=%d Intel=%d\n",
                       i+1, symbols[i], players[i].lives, players[i].intel);
            else
                printf("Player %d (%c): INACTIVE\n", i+1, symbols[i]);
        }

        printf("\n Player %d (%c) Turn\n",
               currentPlayer+1, symbols[currentPlayer]);

        if(isComputer[currentPlayer]){
            move = getComputerMove(map,n,&players[currentPlayer]);
            printf("Computer chose: %c\n",move);
        } else {
            printf("Move (W/A/S/D/Q): ");
            move = acceptInput();
        }

        if(move == 'Q'){
            printf("Player %d quit!\n", currentPlayer+1);

          
            if(players[currentPlayer].row == exitRow && players[currentPlayer].col == exitCol) map[exitRow][exitCol] = EXIT;
            else
                map[players[currentPlayer].row]
                   [players[currentPlayer].col] = EMPTY;

            players[currentPlayer].active = 0;
        }
        else if(validateMove(map,n,&players[currentPlayer],move)){
            updatePlayer(map,&players[currentPlayer],move,symbols[currentPlayer]);
        }
        else{
            players[currentPlayer].lives--;
            printf("Invalid move! Life lost.\n");

            if(players[currentPlayer].lives <= 0){
                printf("Player %d eliminated\n", currentPlayer+1);

                if(players[currentPlayer].row == exitRow && players[currentPlayer].col == exitCol)map[exitRow][exitCol] = EXIT;
                else
                    map[players[currentPlayer].row]
                       [players[currentPlayer].col] = EMPTY;

                players[currentPlayer].active = 0;
            }
        }

        logToFile(map,n,&players[currentPlayer],move,currentPlayer+1);

        if(players[currentPlayer].active &&
           checkWin(&players[currentPlayer])){
            printf("\nPlayer %d wins the mission\n",
                   currentPlayer+1);
            break;
        }

        currentPlayer = (currentPlayer + 1) % PLAYER_COUNT;
    }

    return 0;
}

//call functions

char** initializeMap(int n, Player players[]){

    char **map = malloc(n * sizeof(char*));
    for(int i=0;i<n;i++)
        map[i] = malloc(n * sizeof(char));

    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++)
            map[i][j] = EMPTY;

    int r,c;

    //player start location
    for(int i=0;i<PLAYER_COUNT;i++){
        do{
            r = rand()%n;
            c = rand()%n;
        }while(map[r][c] != EMPTY);

        map[r][c] = symbols[i];
        players[i].row = r;
        players[i].col = c;
    }

    //intel locations
    for(int i=0;i<3;i++){
        do{
            r = rand()%n;
            c = rand()%n;
        }while(map[r][c] != EMPTY);
        map[r][c] = INTEL;
    }

    //lives locations
    for(int i=0;i<2;i++){
        do{
            r = rand()%n;
            c = rand()%n;
        }while(map[r][c] != EMPTY);
        map[r][c] = LIFE;
    }

    //extraction locations
    do{
        r = rand()%n;
        c = rand()%n;
    }while(map[r][c] != EMPTY);

    map[r][c] = EXIT;
    exitRow = r;
    exitCol = c;

    //walls locations
    int wallCount = (n*n)/10;
    for(int i=0;i<wallCount;i++){
        do{
            r = rand()%n;
            c = rand()%n;
        }while(map[r][c] != EMPTY);
        map[r][c] = WALL;
    }

    return map;
}

void displayMap(char **map,int n){
    system("clear");
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++)
            printf("%c ",map[i][j]);
        printf("\n");
    }
}

char acceptInput(){
    char ch;
    scanf(" %c",&ch);
    return toupper(ch);
}

char getComputerMove(char **map,int n,Player *p){
    char moves[4]={'W','A','S','D'};
    char move;
    do{
        move = moves[rand()%4];
    }while(!validateMove(map,n,p,move));
    return move;
}

int validateMove(char **map,int n,Player *p,char move){
    int r=p->row, c=p->col;

    if(move=='W') r--;
    else if(move=='S') r++;
    else if(move=='A') c--;
    else if(move=='D') c++;
    else return 0;

    if(r<0||r>=n||c<0||c>=n) return 0;
    if(map[r][c]==WALL) return 0;

    return 1;
}

void updatePlayer(char **map, Player *p, char move, char symbol){

    int r=p->row, c=p->col;

    if(move=='W') r--;
    else if(move=='S') r++;
    else if(move=='A') c--;
    else if(move=='D') c++;

    if(map[r][c]==INTEL) p->intel++;
    if(map[r][c]==LIFE)  p->lives++;

    if(p->row==exitRow && p->col==exitCol)
        map[p->row][p->col] = EXIT;
    else
        map[p->row][p->col] = EMPTY;

    p->row = r;
    p->col = c;
    map[r][c] = symbol;
}

int checkWin(Player *p){
    return (p->row==exitRow &&
            p->col==exitCol &&
            p->intel==3);
}

void logToFile(char **map,int n,Player *p,char move,int playerNo){
    FILE *fp = fopen("game_log.txt","a");
    if(fp==NULL) return;

    fprintf(fp,"Player %d Move:%c Pos:(%d,%d) Lives:%d Intel:%d\n",
            playerNo,move,p->row,p->col,p->lives,p->intel);

    fclose(fp);
}



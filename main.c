#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>


#define WIDTH          40
#define HEIGHT         20
#define START_LENGTH   3
#define START_CAPACITY 8
#define MIN_DELAY      40
#define HIGHSCORE_FILE "highscore.txt"


#define WALL  '*'
#define EMPTY ' '
#define HEAD  'O'
#define BODY  'o'
#define FOOD  '@'

// Help/Functions
enum Color 
{
    GRAY =8,LIGHT_GREEN= 10, LIGHT_CYAN =11,
    LIGHT_RED =12,LIGHT_MAGENTA =13, YELLOW= 14,WHITE =15
};


typedef enum {UP,DOWN,LEFT,RIGHT} Direction;

typedef struct 
{
    int x;
    int y;
} Point;

typedef struct 
{
    Point *body;          
    int length;                     
    int capacity ;                
    Direction dir;               
    Direction nextDir ;    
} Snake;

typedef struct{
    char **board ;         
    int width;
    int height ;
    Snake snake ;
    Point food ;
    int score ;
    int highScore ;
    int delay;            
    int gameOver ;
    int paused ;
} Game;


void setColor(int color){
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);}

void gotoxy(int x, int y){
    COORD pos = { (SHORT)x,(SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);}

void hideCursor(void){
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);}

void clearKeyboard(void){
    while (_kbhit()) {
        _getch();}}


char **createBoard(int width, int height){
    char **board = (char **)malloc(height * sizeof(char *));
    if (board ==NULL){
        return NULL;
    }
    for (int i = 0; i < height; i++){
        board[i] =(char *)malloc(width * sizeof(char));
        if (board[i] ==NULL) {
            for (int j= 0; j <i; j++) {
                free(board[j]);
            }
            free(board);
            return NULL;
        }
    }
    return board;
}

void freeBoard(char **board, int height) {
    for (int i =0; i <height; i++) {
        free(board[i]);
    }
    free(board);
}


int initSnake(Snake *s,int width,int height) {
    s->capacity =START_CAPACITY;
    s->length =START_LENGTH;
    s->body =(Point *)malloc(s->capacity * sizeof(Point));
    if(s->body == NULL){
        return 0;
    }
    for (int i=0;i <s->length;i++) {
        s->body[i].x =width / 2-i;
        s->body[i].y =height / 2;}
    s->dir =RIGHT;
    s->nextDir =RIGHT;
    return 1;
}

int growSnake(Snake *s) {
    if (s->length == s->capacity){
        int newCapacity =s->capacity * 2;
        Point *temp =(Point *)realloc(s->body,newCapacity * sizeof(Point));
        if(temp == NULL){
            return 0;
        }
        s->body=temp;
        s->capacity=newCapacity;
    }
    s->length++;
    return 1;
}

int isOnSnake(const Snake *s,int x, int y,int count) {
    for (int i =0;i <count;i++) {
        if(s->body[i].x == x && s->body[i].y == y){
            return 1;
        }
    }
    return 0;
}


int loadHighScore(void){
    int best =0;
    FILE *fp =fopen(HIGHSCORE_FILE,"r");
    if (fp != NULL) {
        if (fscanf(fp,"%d",&best) != 1){
            best = 0;
        }
        fclose(fp);
    }
    return best;
}

void saveHighScore(int best){
    FILE *fp = fopen(HIGHSCORE_FILE, "w");
    if (fp != NULL){
        fprintf(fp, "%d", best);
        fclose(fp);
    }
}


void placeFood(Game *g){
    int x, y;
    do{
        x = 1 + rand() % (g->width-2);
        y = 1 + rand() % (g->height-2);
    } while (isOnSnake(&g->snake,x, y,g->snake.length));
    g->food.x = x;
    g->food.y = y;
}

Game *createGame(int delay){
    Game *g = (Game *)malloc(sizeof(Game));
    if (g ==NULL){
        return NULL;
    }
    g->width= WIDTH;
    g->height= HEIGHT;
    g->board= createBoard(g->width, g->height);
    if (g->board ==NULL) {
        free(g);
        return NULL;
    }
    if (!initSnake(&g->snake, g->width, g->height)){
        freeBoard(g->board, g->height);
        free(g);
        return NULL;}

    g->score =0;
    g->highScore= loadHighScore();
    g->delay =delay;
    g->gameOver= 0;
    g->paused =0;
    placeFood(g);
    return g;
}

void destroyGame(Game *g){
    if (g ==NULL){
        return;}
    free(g->snake.body);
    freeBoard(g->board, g->height);
    free(g);
}


void handleInput(Game *g){
    while (_kbhit()){
        int key = _getch();
        if (key ==0 || key ==224){
            key = _getch();
            if (key == 72) key = 'w';
            else if (key == 80) key ='s';
            else if (key == 75) key ='a';
            else if (key == 77) key ='d';
        }
        Direction cur = g->snake.dir;
        switch (key){
            case 'w': case 'W': if (cur != DOWN)  g->snake.nextDir = UP;    break;
            case 's': case 'S': if (cur != UP)    g->snake.nextDir = DOWN;  break;
            case 'a': case 'A': if (cur != RIGHT) g->snake.nextDir = LEFT;  break;
            case 'd': case 'D': if (cur != LEFT)  g->snake.nextDir = RIGHT; break;
            case 'p': case 'P': g->paused = !g->paused; break;
            case 'q': case 'Q': case 27: g->gameOver = 1; break;
        }
    }
}


void updateGame(Game *g){
    Snake *s = &g->snake;
    s->dir = s->nextDir;

    Point newHead = s->body[0];
    if(s->dir ==UP)    newHead.y--;
    if(s->dir== DOWN)  newHead.y++;
    if(s->dir ==LEFT)  newHead.x--;
    if(s->dir ==RIGHT) newHead.x++;

    if(newHead.x <= 0 || newHead.x >= g->width - 1 ||
        newHead.y <= 0 || newHead.y >= g->height - 1){
        g->gameOver = 1;
        return;
    }

    int ate =(newHead.x ==g->food.x && newHead.y == g->food.y);
    int checkCount = ate?s->length: s->length -1;
    if (isOnSnake(s, newHead.x, newHead.y, checkCount)){
        g->gameOver = 1;
        return;
    }

    if(ate && !growSnake(s)){
        g->gameOver = 1;
        return;}

    for(int i = s->length - 1; i > 0; i--){
        s->body[i] = s->body[i - 1];
    }
    s->body[0] = newHead;

    if (ate){
        g->score += 10;
        if (g->delay > MIN_DELAY){
            g->delay -= 3;
        }
        if (s->length>= (g->width - 2) * (g->height-2)){
            g->gameOver = 1;
            return;
        }
        placeFood(g);
    }
}


void buildBoard(Game *g){
    for (int y =0;y < g->height; y++){
        for (int x = 0; x < g->width; x++){
            if (y == 0||y ==g->height -1|| x == 0|| x ==g->width - 1) {
                g->board[y][x] =WALL;
            } else {
                g->board[y][x] =EMPTY;
            }
        }
    }
    g->board[g->food.y][g->food.x]= FOOD;
    for(int i= g->snake.length - 1; i >= 0; i--){
        Point p =g->snake.body[i];
        g->board[p.y][p.x] = (i == 0) ?HEAD :BODY;
    }
}

void drawBoard(const Game *g){
    gotoxy(0, 0);
    for (int y = 0; y < g->height; y++){
        for (int x = 0; x < g->width; x++){
            char c = g->board[y][x];
            if (c == WALL)      setColor(LIGHT_CYAN);
            else if (c ==HEAD) setColor(YELLOW);
            else if (c ==BODY) setColor(LIGHT_GREEN);
            else if (c ==FOOD) setColor(LIGHT_RED);
            putchar(c);
        }
        putchar('\n');
    }
    setColor(WHITE);
    printf(" Score: %-5d  High Score: %-5d  Length: %-4d\n",
           g->score, g->highScore, g->snake.length);
    setColor(GRAY);
    printf(" W/A/S/D or Arrows = Move | P = Pause | Q = Quit\n");
    setColor(LIGHT_MAGENTA);
    printf(g->paused ? "              *** PAUSED ***              \n"
                     : "                                          \n");
    setColor(WHITE);
}


int showMenu(void){
    system("cls");
    setColor(LIGHT_GREEN);
    printf("\n");
    setColor(YELLOW);
    printf("        ~~~  S N A K E   G A M E  ~~~\n\n");
    setColor(WHITE);
    printf("   High Score : %d\n\n", loadHighScore());
    printf("   Choose difficulty:\n");
    setColor(LIGHT_GREEN);
    printf("     [1] Easy\n");
    setColor(YELLOW);
    printf("     [2] Medium\n");
    setColor(LIGHT_RED);
    printf("     [3] Hard\n");
    setColor(GRAY);
    printf("     [Q] Quit\n\n");
    setColor(WHITE);

    clearKeyboard();
    while (1) {
        int key= _getch();
        if(key== '1') return 150;
        if(key== '2') return 100;
        if(key== '3') return 60;
        if(key== 'q' ||key =='Q' ||key ==27) return 0;
    }
}

int showGameOver(Game *g){
    int newRecord =0;
    if (g->score> g->highScore){
        g->highScore =g->score;
        saveHighScore(g->score);
        newRecord = 1;
    }
    gotoxy(0, g->height + 4);
    setColor(LIGHT_RED);
    printf("  ==========  G A M E   O V E R  ==========\n");
    setColor(WHITE);
    printf("     Final Score  : %d\n", g->score);
    printf("     Snake Length : %d\n", g->snake.length);
    if (newRecord) {
        setColor(YELLOW);
        printf("     *** NEW HIGH SCORE! ***\n");
    }
    setColor(WHITE);
    printf("\n     Play again? (Y/N)\n");

    Sleep(500);
    clearKeyboard();
    while (1) {
        int key = _getch();
        if (key == 'y' || key == 'Y') return 1;
        if (key == 'n' || key == 'N' || key == 27) return 0;
    }
}

// Starting
int main(void){
    srand((unsigned int)time(NULL));
    hideCursor();

    int playAgain = 1;
    while (playAgain){
        int delay = showMenu();
        if (delay == 0){
            break;
        }

        Game *game = createGame(delay);
        if (game == NULL){
            printf("Error: Not enough memory to start the game!\n");
            return 1;
        }

        system("cls");
        while (!game->gameOver){
            handleInput(game);
            if (!game->paused){
                updateGame(game);
            }
            buildBoard(game);
            drawBoard(game);
            int vertical = (game->snake.dir ==UP ||game->snake.dir ==DOWN);
            Sleep(vertical ? game->delay * 3 / 2 : game->delay);
        }

        playAgain =showGameOver(game);
        destroyGame(game);
    }

    setColor(WHITE);
    system("cls");
    printf("Thanks for playing Snake! Goodbye.\n");
    return 0;
}

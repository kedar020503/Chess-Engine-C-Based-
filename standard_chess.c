#include<stdio.h>
#include <stdlib.h> 
#include <string.h>   
#include <math.h>   
#include <ctype.h>

#define SEARCH_INF 1000000000
#define SEARCH_MATE 100000000


static const int pieceValue[16] = {
    500,320,330,900,20000,330,320,500,100,100,100,100,100,100,100,100
};

static const int wh_chhotu[64] = {
     0,  0,  0,  0,  0,  0,  0,  0,
    50, 50, 50, 50, 50, 50, 50, 50,
    10, 10, 20, 30, 30, 20, 10, 10,
     5,  5, 10, 25, 25, 10,  5,  5,
     0,  0,  0, 20, 20,  0,  0,  0,
     5, -5,-10,  0,  0,-10, -5,  5,
     5, 10, 10,-20,-20, 10, 10,  5,
     0,  0,  0,  0,  0,  0,  0,  0
};
static const int bl_chhotu[64] = {
    0,  0,  0,  0,  0,  0,  0,  0,
    5, 10, 10,-20,-20, 10, 10,  5,
    5, -5,-10,  0,  0,-10, -5,  5,
    0,  0,  0, 20, 20,  0,  0,  0,
    5,  5, 10, 25, 25, 10,  5,  5,
    10, 10, 20, 30, 30, 20, 10, 10,
    50, 50, 50, 50, 50, 50, 50, 50,
    0,  0,  0,  0,  0,  0,  0,  0
};

static const int wh_ghoda[64] = {
 -50,-40,-30,-30,-30,-30,-40,-50,
 -40,-20,  0,  0,  0,  0,-20,-40,
 -30,  0, 10, 15, 15, 10,  0,-30,
 -30,  5, 15, 20, 20, 15,  5,-30,
 -30,  0, 15, 20, 20, 15,  0,-30,
 -30,  5, 10, 15, 15, 10,  5,-30,
 -40,-20,  0,  5,  5,  0,-20,-40,
 -50,-40,-30,-30,-30,-30,-40,-50
};
static const int bl_ghoda[64] = {
    -50,-40,-30,-30,-30,-30,-40,-50,
    -40,-20,  0,  5,  5,  0,-20,-40,
    -30,  5, 10, 15, 15, 10,  5,-30,
    -30,  0, 15, 20, 20, 15,  0,-30,
    -30,  5, 15, 20, 20, 15,  5,-30,
    -30,  0, 10, 15, 15, 10,  0,-30,
    -40,-20,  0,  0,  0,  0,-20,-40,
    -50,-40,-30,-30,-30,-30,-40,-50
};

static const int wh_unta[64] = {
 -20,-10,-10,-10,-10,-10,-10,-20,
 -10,  0,  0,  0,  0,  0,  0,-10,
 -10,  0,  5, 10, 10,  5,  0,-10,
 -10,  5,  5, 10, 10,  5,  5,-10,
 -10,  0, 10, 10, 10, 10,  0,-10,
 -10, 10, 10, 10, 10, 10, 10,-10,
 -10,  5,  0,  0,  0,  0,  5,-10,
 -20,-10,-10,-10,-10,-10,-10,-20
};
static const int bl_unta[64] = {
    -20,-10,-10,-10,-10,-10,-10,-20,
    -10,  5,  0,  0,  0,  0,  5,-10,
    -10, 10, 10, 10, 10, 10, 10,-10,
    -10,  0, 10, 10, 10, 10,  0,-10,
    -10,  5,  5, 10, 10,  5,  5,-10,
    -10,  0,  5, 10, 10,  5,  0,-10,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -20,-10,-10,-10,-10,-10,-10,-20
};

static const int wh_hatti[64] = {
  0,  0,  0,  0,  0,  0,  0,  0,
  5, 10, 10, 10, 10, 10, 10,  5,
 -5,  0,  0,  0,  0,  0,  0, -5,
 -5,  0,  0,  0,  0,  0,  0, -5,
 -5,  0,  0,  0,  0,  0,  0, -5,
 -5,  0,  0,  0,  0,  0,  0, -5,
 -5,  0,  0,  0,  0,  0,  0, -5,
  0,  0,  0,  5,  5,  0,  0,  0
};
static const int bl_hatti[64] = {
    0,  0,  0,  5,  5,  0,  0,  0,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    5, 10, 10, 10, 10, 10, 10,  5,
    0,  0,  0,  0,  0,  0,  0,  0
};

static const int wh_rani[64] = {
 -20,-10,-10, -5, -5,-10,-10,-20,
 -10,  0,  0,  0,  0,  0,  0,-10,
 -10,  0,  5,  5,  5,  5,  0,-10,
  -5,  0,  5,  5,  5,  5,  0, -5,
   0,  0,  5,  5,  5,  5,  0, -5,
 -10,  5,  5,  5,  5,  5,  0,-10,
 -10,  0,  5,  0,  0,  0,  0,-10,
 -20,-10,-10, -5, -5,-10,-10,-20
};
static const int bl_rani[64] = {
   -20,-10,-10, -5, -5,-10,-10,-20,
    -10,  0,  5,  0,  0,  0,  0,-10,
    -10,  5,  5,  5,  5,  5,  0,-10,
    0,  0,  5,  5,  5,  5,  0, -5,
    -5,  0,  5,  5,  5,  5,  0, -5,
    -10,  0,  5,  5,  5,  5,  0,-10,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -20,-10,-10, -5, -5,-10,-10,-20
};

static const int wh_raja_open[64] = {
 -30,-40,-40,-50,-50,-40,-40,-30,
 -30,-40,-40,-50,-50,-40,-40,-30,
 -30,-40,-40,-50,-50,-40,-40,-30,
 -30,-40,-40,-50,-50,-40,-40,-30,
 -20,-30,-30,-40,-40,-30,-30,-20,
 -10,-20,-20,-20,-20,-20,-20,-10,
  20, 20,  0,  0,  0,  0, 20, 20,
  20, 30, 10,  0,  0, 10, 30, 20
};
static const int bl_raja_open[64] = {
    20, 30, 10,  0,  0, 10, 30, 20,
    20, 20,  0,  0,  0,  0, 20, 20,
    -10,-20,-20,-20,-20,-20,-20,-10,
    -20,-30,-30,-40,-40,-30,-30,-20,
    -30,-40,-40,-50,-50,-40,-40,-30,
    -30,-40,-40,-50,-50,-40,-40,-30,
    -30,-40,-40,-50,-50,-40,-40,-30,
    -30,-40,-40,-50,-50,-40,-40,-30
};

static const int wh_raja_end[64] = {
 -50,-40,-30,-20,-20,-30,-40,-50,
 -30,-20,-10,  0,  0,-10,-20,-30,
 -30,-10, 20, 30, 30, 20,-10,-30,
 -30,-10, 30, 40, 40, 30,-10,-30,
 -30,-10, 30, 40, 40, 30,-10,-30,
 -30,-10, 20, 30, 30, 20,-10,-30,
 -30,-30,  0,  0,  0,  0,-30,-30,
 -50,-30,-30,-30,-30,-30,-30,-50
};
static const int bl_raja_end[64] = {
    -50,-30,-30,-30,-30,-30,-30,-50,
    -30,-30,  0,  0,  0,  0,-30,-30,
    -30,-10, 20, 30, 30, 20,-10,-30,
    -30,-10, 30, 40, 40, 30,-10,-30,
    -30,-10, 30, 40, 40, 30,-10,-30,
    -30,-10, 20, 30, 30, 20,-10,-30,
    -30,-20,-10,  0,  0,-10,-20,-30,
    -50,-40,-30,-20,-20,-30,-40,-50
};

typedef struct{
    int clr;
    int row;
    int column;
    int flag;
}player;

typedef struct{
    int color;
    int goti;
}place;

typedef struct {
    int from;
    int to;
    int flag;
}Move;

typedef struct{
    Move pgn[20000];
    int mvno;
    place board[64];
    player white[16];
    player black[16];
    int turn;
}game;

int giveindex(player *cur){
    return (cur->row * 8) + cur->column;
}

game newgame(){
    game new;
    int i = 0, k = 0;
    new.mvno=0;
for(int i=0;i<20000;i++){
    new.pgn[i].to=-1;
    new.pgn[i].from=-1;
    new.pgn[i].flag=0;
}

    while (i < 2){
        int j = 0;
        while(j < 8){
            new.white[j+k].column = j;
            new.white[j+k].row = i;
            new.white[j+k].clr = 1;
            new.white[j+k].flag = 0;
            j++;
        }
        i++;
        k = 8;
    }

    i = 7;
    k = 0;
    while (i > 5){
        int j = 0;
        while(j < 8){
            new.black[j+k].column = j;
            new.black[j+k].row = i;
            new.black[j+k].clr = 0;
            new.black[j+k].flag = 0;
            j++;
        }
        i--;
        k = 8;
    }

    for(int j = 0; j < 64; j++){
        new.board[j].color = -1;
        new.board[j].goti = -1;
    }

    for(i = 0; i < 16; i++){
        new.board[giveindex(&new.black[i])].color = 0;
        new.board[giveindex(&new.black[i])].goti = i;
        new.board[giveindex(&new.white[i])].color = 1;
        new.board[giveindex(&new.white[i])].goti = i;
    }
    new.turn = 1;
    return new;
}

void reset_game(game *new){
        int i = 0, k = 0;
    new->mvno=0;
for(int i=0;i<20000;i++){
    new->pgn[i].to=-1;
    new->pgn[i].from=-1;
    new->pgn[i].flag=0;
}
    while (i < 2){
        int j = 0;
        while(j < 8){
            new->white[j+k].column = j;
            new->white[j+k].row = i;
            new->white[j+k].clr = 1;
            new->white[j+k].flag = 0;
            j++;
        }
        i++;
        k = 8;
    }
    i = 7;
    k = 0;
    while (i > 5){
        int j = 0;
        while(j < 8){
            new->black[j+k].column = j;
            new->black[j+k].row = i;
            new->black[j+k].clr = 0;
            new->black[j+k].flag = 0;
            j++;
        }
        i--;
        k = 8;
    }
    for(int j = 0; j < 64; j++){
        new->board[j].color = -1;
        new->board[j].goti = -1;
    }
    for(i = 0; i < 16; i++){
        new->board[giveindex(&new->black[i])].color = 0;
        new->board[giveindex(&new->black[i])].goti = i;
        new->board[giveindex(&new->white[i])].color = 1;
        new->board[giveindex(&new->white[i])].goti = i;
    }
    new->turn = 1;
}

void printboard(game *new) {
    char *pieces[2][16] = {
        {"♜","♞","♝","♛","♚","♝","♞","♜", "♟︎","♟︎","♟︎","♟︎","♟︎","♟︎","♟︎","♟︎"},
        {"♖","♘","♗","♕","♔","♗","♘","♖", "♙","♙","♙","♙","♙","♙","♙","♙"}
    };

    printf("\n    A   B   C   D   E   F   G   H\n");
    printf("  +---+---+---+---+---+---+---+---+\n");

    for(int i=0;i<2;i++){
        for(int j=0;j<16;j++){
            if(i==0){
                if(new->black[j].flag==2){
                    pieces[i][j]="♛";
                }
                else if(new->black[j].flag==3){
                    pieces[i][j]="♜";
                }
                else if(new->black[j].flag==4){
                    pieces[i][j]="♝";
                }
                else if(new->black[j].flag==5){
                    pieces[i][j]="♞";
                }
            }
            else{
                if(new->white[j].flag==2){
                    pieces[i][j]="♕";
                }
                else if(new->white[j].flag==3){
                    pieces[i][j]="♖";
                }
                else if(new->white[j].flag==4){
                    pieces[i][j]="♗";
                }
                else if(new->white[j].flag==5){
                    pieces[i][j]="♘";
                }
            }
        }
    }

    for (int row = 7; row >= 0; row--) {
        printf("%d |", row + 1);
        for (int col = 0; col < 8; col++) {
            int idx = row * 8 + col;
            int color = new->board[idx].color;
            int goti = new->board[idx].goti;

            if (goti == -1) {
                printf("   |");
            } else {
                printf(" %s |", pieces[color][goti]);
            }
        }
        printf(" %d\n", row + 1);
        printf("  +---+---+---+---+---+---+---+---+\n");
    }

    printf("    A   B   C   D   E   F   G   H\n\n");

}

int main() {

    game new=newgame();
    printboard(&new);
    return 0;
}

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <conio.h>

struct MovableObject {
    int X, Y;
    int fX, fY;
};
struct MovableObject Ball;

const char Max_X = 41;
const char Max_Y = 15;

char P1_bar = 0, P2_bar = 0;
char P1_point = 0, P2_point = 0;
char Long = 0;
char BarLength = 5;

void StartGame(){
    Ball.X = (Max_X/2)+(rand()%6)-2;
    Ball.Y = (Max_Y/2)+(rand()%6)-2;

    Ball.fX = (rand()%2) ? 1 : -1;
    Ball.fY = (rand()%2) ? 1 : -1;
}

bool getInput(){
    unsigned char input;

    switch(input=getch()){
    case 0:
    case 224:
        switch(input=getch()){
        case 72: ///P2 = up
            /*if(P2_bar!=0)*/P2_bar-=2;
            return true;
            break;
        case 80: ///P2 = down
            /*if(P2_bar+BarLength!=Max_Y)*/P2_bar+=2;
            return true;
            break;
        }
        break;
    case 119: ///P1 = up
        /*if(P1_bar!=0)*/P1_bar-=2;
        return true;
        break;
    case 115: ///P1 = down
        /*if(P1_bar+BarLength!=Max_Y)*/P1_bar+=2;
        return true;
        break;
    }
    return false;
}

void When_Next_To_Bounds(){
    if(Ball.X==0){//Player 1 side
        if(Ball.Y<P1_bar-1 || Ball.Y>P1_bar+BarLength-1){
            if(P2_point<99)P2_point += 1;
            StartGame();
            Long=Long/2;
            return;
        } else {
            Long+=1;
            Ball.fX = 1;
        }
    }
    else if(Ball.X==Max_X-1){//Player 2 side
        if(Ball.Y<P2_bar-1 || Ball.Y>P2_bar+BarLength-1){
            if(P1_point<99)P1_point += 1;
            StartGame();
            Long=Long/2;
            return;
        } else {
            Long+=1;
            Ball.fX = -1;
        }
    }

    if(Ball.Y==0 || Ball.Y==Max_Y-1){//Celing & Bottom
        Ball.fY *= -1;
    }
}

void Update(){
    When_Next_To_Bounds();

    Ball.X += Ball.fX;
    Ball.Y += Ball.fY;
}

bool ScorePosition(char y, char x, char *p){
    if(x==(Max_X/2)-1){
        *p = P1_point;
        return ((x==((Max_X/2)-1))&&(y==(Max_Y/2)));
    } else {
        *p = P2_point;
        return ((x==((Max_X/2)+1))&&(y==(Max_Y/2)));
    }
}

void buildFrame(){
    char p = 0;
    printf("\x1b[?25l\x1b[0H");
    for(register char y=0;y<(Max_Y)+1;y++){
        if(y>(P1_bar-1) && y<(P1_bar+BarLength)) printf("\272");
        else printf(" ");
        for(register char x=0;x<(Max_X);x++){
            if(y==Ball.Y && x==Ball.X) printf(" O");
            else if(ScorePosition(y,x,&p))printf("%2d", p);
            else if(x == (Max_X/2) || x == 0 || x == Max_X-1)printf(" \x1b[90mx\x1b[0m");
            else printf("  ");
        }
        if(y>(P2_bar-1) && y<(P2_bar+BarLength))printf(" \272\n");
        else printf("  \n");
    }
}

int main(){
    int tick = 0;
    bool Call_New_Frame = false;

    StartGame();
    buildFrame();

    while(1){

        if(kbhit())Call_New_Frame = getInput();

        if(tick>2-Long){
            Update();
            Call_New_Frame = true;
            tick = 0;
        }
        else tick++;
        if(Call_New_Frame){
            buildFrame();
        }

    }
    return 0;
}

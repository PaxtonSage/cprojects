#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <stdbool.h>

#define mapHeight 15 + 2
#define mapWidth 25 + 2
char map[mapHeight][mapWidth+1];

void initMap();
void updateMap();
void playerMove(int x, int y);

int playerx;
int playery;

char whitespace[100] = "  >   ";

struct Enemy {
    bool active;
    int x;
    int y;
} enemy[100];

int main(int argc, char *argv[]) {
    char buffer[100];
    char input;


    playerx = 3;
    playery = 3;
    initMap();

    while(input = getch()) {
        switch(input) {
            case 'w':
                playerMove(0, -1);
                break;
            case 's':
                playerMove(0, 1);
                break;
            case 'a':
                playerMove(-1, 0);
                break;
            case 'd':
                playerMove(1, 0);
                break;
            case 'q':
            case '\e':
                return 0;
                break;


        }
        updateMap();
    }

    return 0;
}

void playerMove(int x, int y) {
    if(map[playery + y][playerx + x] == '.') {
        playerx += x;
        playery += y;
    }
}

void initMap() {
    system("cls");
    for(int y=0; y<mapHeight; y++) {
        for(int x=0; x<mapWidth; x++) {
            map[y][x] = '.';
        }
    }


    for(int x=0; x<mapWidth; x++) {
        map[0][x] = '-';
        map[mapHeight-1][x] = '-';
    }
    for(int y=0; y<mapHeight; y++) {
        map[y][0] = '|';
        map[y][mapWidth-1] = '|';
    }

    updateMap();
}

void updateMap() {
    system("cls");
    printf("%spress 'esc' or 'q' to exit \n\n", whitespace);
    for(int y=0; y<mapHeight; y++) {
        printf("%s", whitespace);
        for(int x=0; x<mapWidth+1; x++) {
            //char balls[2] = {map[y][x], '\0'};
            //puts(balls);
            if(x==mapWidth) {
                printf("\n");
            }
            if(x==playerx && y==playery) {
                printf("@");
            } else {
                printf("%c", map[y][x]);
            }
        }
    }
    printf("\n\n");
}

#include "../include/BoardPreparation.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "../include/Structs.h"

void BoardPreparation( Board *gameBoard,char **board,int rows, int cols,int level, int difficulty) {

    int i,j,row,col,unique;
    int hp;
    gameBoard->RoomCount = level;
    unsigned int seed = (time(NULL) ^ getpid());
    srand(seed);
    //Entering the floor on the dungeon
    for( i=0;i<rows;i++) {
        for( j=0;j<cols;j++)
            board[i][j]='.';
    }


    //if at least the first floor has been cleared walls will rise up and create a mysterious labyrinth
    if(level!=1){
        if (rows>cols){
            int col_index=cols / level;
            int passage = rand() % rows;
            if (cols / level >= cols)
                col_index = cols - 1;
            for (i=0;i<rows;i++){
                board[i][col_index]='#';
                if (i==passage)
                    board[i][cols/level]='.';
            }
        }else if (cols>rows){
            int passage = rand() % cols;
            int row_index=rows / level;
            if (rows / level >= rows)
                row_index = rows - 1;
            for (j=0;j<cols;j++){
                board[rows/level][j]='#';
                if (j==passage)
                    board[row_index][j]='.';
            }
        }
    }

    gameBoard->MonsterCount=0;
    //Loop through each room of the level's floor
    for (int RoomId=0;RoomId<level;RoomId++) {
        Room *room=&gameBoard->rooms[RoomId];
        room->Height=rows/level;
        room->Width=cols/level;
        if (level!=1) {
            room->StartingRow = ((RoomId+1) * (rows / level)) % (rows - room->Height);
            room->StartingCol = ((RoomId+1) * (cols / level)) % (cols - room->Width);
        }else {
            room->StartingRow=0;
            room->StartingCol=0;
        }
        //entering the correct number of enemies for each room
        int monster;
        switch(difficulty)
        {
            case 1:
                monster=2;

            break;
            case 2:
                monster=4;

            break;
            case 3:
                monster=6;
            break;
            default:
                exit(1);
        }
        room->CurrentMonsterCapacity=1+rand()%monster;
        gameBoard->MonsterCount+=room->CurrentMonsterCapacity;

        room->monsters = (Monster *)malloc(room->CurrentMonsterCapacity * sizeof(Monster));
        if (room->monsters == NULL) {
            printf("Error allocating memory for monsters.\n");
            exit(1);
        }

        //placing the correct number of enemies and their hit points on the room
        for (int j=0;j<room->CurrentMonsterCapacity;j++) {
            switch(difficulty){
                case 1:
                    hp=1;
                break;
                case 2:
                    hp=4;
                break;
                case 3:
                    hp=7;
                break;
            }
            room->monsters[j].hp=hp+rand()%3;
            do {
                unique=1;
                row=room->StartingRow+1+rand()%(room->Height-1);
                col=room->StartingCol+1+rand()%(room->Width-1);
                for (i=0;i<j;i++) {
                    if ((room->monsters[i].row==row && room->monsters[i].col==col) || board[row][col]=='#' ) {
                        unique=0;
                        break;
                    }
                }
            }while (!unique);
            room->monsters[j].RoomId=RoomId;
            room->monsters[j].row=row;
            room->monsters[j].col=col;
            for (i=0;i<gameBoard->CharacterCount;i++) {
                if (room->monsters[i].RoomId!=gameBoard->characters[i].RoomId) {
                    room->monsters[i].status=0;
                }else
                    room->monsters[i].status=1;
            }

            board[room->monsters[j].row][room->monsters[j].col]='0'+room->monsters[j].hp;
        }


        //placing the correct number of objects on the room
        int attempts = 0, max_attempts = 100;
        unique=1;
        do {

            row=room->StartingRow+rand()%(room->Height);
            col=room->StartingCol+rand()%(room->Width);
            if (room->object.row==row && room->object.col==col) {
                unique=0;
                break;
            }
            if (board[row][col]!='.') {
                unique=0;
                attempts++;
            }
            if (attempts > max_attempts) {
                printf("Failed to place object after %d attempts. Room might be too full.\n", max_attempts);
                exit(1);
            }
        }while (!unique);
        if (unique) {
            room->object.row = row;
            room->object.col = col;
            board[row][col] = '@';
        }

        //placing the correct number of characters in the board
        if (!RoomId) {
            for (int i=0;i<gameBoard->CharacterCount;i++) {
                do {
                    unique=1;
                    row = room->StartingRow+1+rand()%(room->Height-2);
                    col = room->StartingCol+1+rand()%(room->Width-2);
                        if (board[row][col]!='.') {
                            unique=0;
                        }
                }while (!unique);
                gameBoard->characters[i].row = row;
                gameBoard->characters[i].col = col;
                board[row][col]=gameBoard->characters[i].name;
            }
        }
    }
}
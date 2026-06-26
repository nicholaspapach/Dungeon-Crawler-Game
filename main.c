/*
 * PAPACHARALAMPOUS NIKOLAOS
 * AM: 2022202400160
 * dit24160@uop.gr
 *
 * PAPAGEORGAKOPOULOU DANAH-ZAXAROULA
 * AM: 2022202200237
 * dit22237@uop.gr
 */
//

//All functions that are going to be used in the program
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>
#include "include/ArrayInitialization.h"
#include "include/ArrayUninitialization.h"
#include "include/BoardPreparation.h"
#include "include/CharacterMovement.h"
#include "include/DiceRoller.h"
#include "include/ShowArray.h"
#include "../include/Structs.h"
#define playerTurn 0
#define computerTurn 1

//Main program
int main(void) {
	Board GameBoard;
	int rows, cols;
	int max_character_number=4;
	GameBoard.characters[5];
	int character_number=0; // the selected character
	int difficulty;
	int level=0;
	char input;
	int CharacterFlag;
	int i,j;


	//Making the random number generator actually have random numbers
	srand(time(NULL));

	//Making the starting row and column indexes
	do {
		rows=(rand()%2)+5;
		cols=(rand()%2)+5;
		//There has to be at least 25 spaces in the starting array to have enough space for all the things that are needed to spawn
		//and for the characters to be able to move around in all 3 difficulties
	} while(rows < 4 || cols < 4);

	//Making a simple character selection
	int pickedB=0,
	pickedD=0,
	pickedE=0,
	pickedW=0;
	do
	{
		CharacterFlag=0;
		if (!pickedB)
			printf("Will you use the character Barbarian?(B)\n");
		if (!pickedD)
			printf("Will you use the character Dwarf?(D)\n");
		if (!pickedE)
			printf("Will you use the character Elf?(E)\n");
		if (!pickedW)
			printf("Will you use the character Wizard?(W)\n");
		printf("Will you quit the character selection?(Q)\n");

		scanf(" %c",&input);

		int ch;
		while ((ch = getchar()) != '\n');

		input=toupper(input);
		switch (input) {
			case 'B':
				if (!pickedB) {
					CharacterFlag=1;
					GameBoard.characters[character_number].name='B';
					GameBoard.characters[character_number].hp=8;
					pickedB=1;
					GameBoard.characters[character_number].RoomId=0;
				}
			break;
			case 'D':
				if (!pickedD) {
					CharacterFlag=1;
					GameBoard.characters[character_number].name='D';
					GameBoard.characters[character_number].hp=7;
					pickedD=1;
					GameBoard.characters[character_number].RoomId=0;
				}
			break;
			case 'E':
				if (!pickedE) {
					CharacterFlag=1;
					GameBoard.characters[character_number].name='E';
					GameBoard.characters[character_number].hp=6;
					pickedE=1;
					GameBoard.characters[character_number].RoomId=0;
				}
			break;
			case 'W':
				if (!pickedW) {
					CharacterFlag=1;
					GameBoard.characters[character_number].name='W';
					GameBoard.characters[character_number].hp=4;
					pickedW=1;
					GameBoard.characters[character_number].RoomId=0;
				}
			break;
			case 'Q':
				CharacterFlag=2;
			break;

			default:
				printf("This is not a valid character, try again\n");
		}
		if (CharacterFlag==1) {
			max_character_number-=1;
			character_number++;
		}else if (CharacterFlag==2) {//checking for any miss input from the user during character selection
			if (character_number==0) {
				printf("No character was selected\n");
				exit(1);
			}
			break;
		}
	}while(max_character_number !=0);
	printf("The character selection is over now\n");
	GameBoard.CharacterCount=character_number;

	//Checking the difficulty chosen
	printf("Which difficulty will you choose?(1-3)\n");
	printf("!Easy!\n!!Normal!!\n!!!Hard!!!\n");
	scanf("%d",&difficulty);

	int ch2;
	while ((ch2 = getchar()) != '\n');

	switch(difficulty) {
		case 1:
			printf("Easy mode was selected\n");
		break;
		case 2:
			printf("Normal mode was selected\n");
		break;
		case 3:
			printf("Hard mode was selected\n");
		break;
		default:
			printf("Invalid difficulty was selected, exiting program\n");
		exit(1);
	}
	while(1) {
		char **board;

		//function to create the board
		ArrayInitialization(&board,rows,cols,level);
		level+=1;

		//todo: start working on the characters, their hp and their movements
		//todo: same thing but with the enemies's movements
		GameBoard.rooms=(Room *)malloc(sizeof(Room)*level);
		if (GameBoard.rooms == NULL) {
			printf("Memory allocation failed for rooms\n");
			exit(1);
		}

		//Calling the function to ready the board and the entities of the game
		BoardPreparation(&GameBoard,board,rows,cols,level,difficulty); // todo: should check the level

		int turn;
		while(1) {

			//checking if there are still monsters in the board
			int isThereMonster=0;
			for (i=0;i<rows;i++) {
				for (j=0;j<cols;j++) {
					if (isdigit(board[i][j]))
						isThereMonster++;
				}
			}
			if ((GameBoard.characters[0].hp>0 ||GameBoard.characters[1].hp>0 ||GameBoard.characters[2].hp>0 ||GameBoard.characters[4].hp>0) && GameBoard.MonsterCount>0) {
				//Calling the function to show the board
				ShowArray(&GameBoard,board,rows,cols,pickedB,pickedD,pickedE,pickedW);

				//Calling the function for the movement of the characters
				turn=playerTurn;
				printf("Its the turn of the heroes\n");
				for (j=0;j<GameBoard.RoomCount;j++) {
					for (i=0; i<GameBoard.CharacterCount; i++) {
						CharacterMovement(&GameBoard,board,rows,cols,level-1,difficulty,turn,i,j);
					}
				}

				//Calling the function to show the board
				ShowArray(&GameBoard,board,rows,cols,pickedB,pickedD,pickedE,pickedW);

				printf("Its is the turn of the dark forces\n");
				//Calling the function for the movement of the enemy characters
				turn=computerTurn;
				if (isThereMonster>0) {
					for (j=0;j<GameBoard.RoomCount;j++) {
						for (i=0; i<GameBoard.MonsterCount; i++) {
							CharacterMovement(&GameBoard,board,rows,cols,level-1,difficulty,turn,i,j);
						}
					}
				}

			}else if ((GameBoard.characters[0].hp>0 ||GameBoard.characters[1].hp>0 ||GameBoard.characters[2].hp>0 ||GameBoard.characters[4].hp>0)&&isThereMonster==0) {
				//Calling the function for destroying the board of the game
				printf("Congratulations, you cleared the level %d!!\n",level);
				ArrayUninitialization(board,cols);
				for (i=0;i<(level-1);i++) {
					free(GameBoard.rooms[level].monsters);
				}
				break;
			}else if (GameBoard.characters[0].hp==0||GameBoard.characters[1].hp==0||GameBoard.characters[2].hp==0||GameBoard.characters[4].hp==0) {
				printf("The dark forces have won the war, the world will be destroyed\n");
				exit(1);
			}
		}
	}
	return 0;
}
#include "../include/DiceRoller.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

int diceRoller(int turn,Board *gameBoard,int entity) {
    char *dice_sides[]={"skull", "skull", "skull", "white", "white", "black"};
    srand(time(NULL));
    int damage=0;
    int defence=0;
    if (turn==0) {

        printf("player's turn\n");

        char player1= rand () % 6;
        char player2= rand () % 6;
        char player3= rand () % 6;

        printf( " the battle dice showed... :\n");
        printf( "first: %s\n",dice_sides[player1]);
        printf( "second: %s\n",dice_sides[player2]);
        printf("third: %s\n",dice_sides[player3]);
        if (player1<3) {
            damage++;
        }
        if (player2<3) {
            damage++;
        }
        if (player3<3) {
            damage++;
        }

        char defender1= rand() % 6;
        char defender2= rand() % 6;

        printf("The defence dice showed... :\n");
        printf("first: %s\n",dice_sides[defender1]);
        printf("second: %s\n",dice_sides[defender2]);

        if (defender1==5) {
            defence++;
        }
        if (defender2==5) {
            defence++;
        }
        switch (gameBoard->characters[entity].name) {
            case 'B':
                printf("Barbarian attacked with %d skull(s); the monster defended with %d black shields and lost %d hit points\n",&damage,&defence,abs(damage-defence));
                break;
            case 'D':
                printf("Dwarf attacked with %d skull(s); the monster defended with %d black shields and lost %d hit points\n",&damage,&defence,abs(damage-defence));
                break;
            case 'E':
                printf("Elf attacked with %d skull(s); the monster defended with %d black shields and lost %d hit points\n",&damage,&defence,abs(damage-defence));
                break;
            case 'W':
                printf("Wizard attacked with %d skull(s); the monster defended with %d black shields and lost %d hit points\n",&damage,&defence,abs(damage-defence));
                break;
        }
        return damage-defence;
    }
    if (turn==1) {

        printf("Zargon's turn\n");

        char dice1= rand () %6;
        char dice2= rand () % 6;

        printf(" Zargon's battle dice showed... :\n");
        printf("first: %s\n", dice_sides[dice1]);
        printf("second: %s\n", dice_sides[dice2]);

        if (dice1 < 3) {
            damage++;
        }
        if (dice2 < 3) {
            damage++;
        }

        char defender1= rand() % 6;
        char defender2= rand() % 6;

        printf("The defence dice showed... :\n");
        printf("first: %s\n",dice_sides[defender1]);
        printf("second: %s\n",dice_sides[defender2]);

        if (defender1==5) {
            damage--;
        }
        if (defender2==5) {
            damage--;
        }

        return damage;
    }

}

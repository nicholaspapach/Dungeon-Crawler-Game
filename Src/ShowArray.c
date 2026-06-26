#include "../include/ShowArray.h"
#include <stdio.h>

void ShowArray(Board *gameBoard,char **arr, int rows, int cols,int pickedB,int pickedD,int pickedE,int pickedW)
{
    int i, j;
    printf("   ");
    for (i = 0; i < cols; i++)
        printf("%c ", 97+i);
    printf("\n------------------------\n");
    for (i = 0; i < rows; i++)
    {
        printf("%d| ",i+1);
        for ( j = 0; j < cols; j++) {
            putchar(arr[i][j]);
            printf(" ");
        }

        putchar('\n');
    }
    for (i = 0; i < 4; i++) {
        switch (gameBoard->characters[i].name) {
            case 'B':
                if (pickedB)
                printf("Barbarian: %d  |  ",gameBoard->characters[i].hp);
            break;
            case 'D':
                if (pickedD)
                printf("Dwarf: %d  |  ",gameBoard->characters[i].hp);
            break;
            case 'E':
                if (pickedE)
                printf("Elf: %d  |  ",gameBoard->characters[i].hp);
                break;
            case 'W':
                if (pickedW)
                printf("Wizard: %d  ",gameBoard->characters[i].hp);
                break;
        }

    }
    printf("\n");
}
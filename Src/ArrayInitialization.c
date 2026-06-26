#include "../include/ArrayInitialization.h"
#include <stdio.h>
#include <stdlib.h>

void ArrayInitialization(char ***array, int rows, int cols, const int level)
{
    //Variable initialization
    int i;

    //Checking which side of the board will be increased for each level passed
    if (level!=0)
    {
        if(rows>cols) {
            cols+=4+(rand()%8);
            rows+=2;
        }
        else if(cols>rows) {
            rows+=4+(rand()%8);
            cols+=2;
        }
    }

    //1st memory allocation
    *array = (char **)malloc(rows * sizeof(char *));

    //Error checker
    if (*array != NULL)
    {

        //2nd memory allocation
        for(i=0;i<rows;i++)
        {
            (*array)[i]=(char *)malloc(cols*sizeof(char));

            //2nd error checker
            if ((*array)[i] == NULL)
            {
                printf("Memory allocation failed in ArrayInitialization()\n");
                exit(1);
            }

        }
    }else
    {
        printf("Memory allocation error in ArrayInitialization()\n");
        exit(2);
    }
}
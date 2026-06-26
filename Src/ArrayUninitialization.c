#include "../include/ArrayUninitialization.h"
#include <stdlib.h>
void ArrayUninitialization(char **array,int cols)
{
    int i;
    for(i=0;i<cols;i++)
        free(array[i]);
    free(array);
}
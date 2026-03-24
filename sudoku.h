#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern char **grid;

void  initGrid(char ***grid_ptr);
void  freeGrid(char **grid_ptr);

void *checkColumn (void *pos);
void *checkRow    (void *pos);
void *checkSubgrid(void *pos);

typedef struct
{
    int row;
    int col;
} Position;

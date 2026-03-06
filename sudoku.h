#pragma once
#include <stdio.h>
#include <stdlib.h>

extern char **grid;

void *checkColumn(void *);
void *checkRow(void *);
void *checkSubgrid(void *);
void initGrid(char ***);
void freeGrid(char **);

typedef struct
{
  char row;
  char col;
} Position;


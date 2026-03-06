#include "sudoku.h"

char **grid = NULL;

void initGrid(char ***grid1)
{
  *grid1 = (char**)malloc(sizeof(char*) * 9);
  for(int i=0; i<9; i++)
    (*grid1)[i] = (char*)malloc(sizeof(char) * 9);
  return;
}

void freeGrid(char **grid)
{
  for(int i=0; i<9; i++)
    free(grid[i]);
  free(grid);
  return;
}

void *checkSubgrid(void *pos)
{
  char *ret = (char*)malloc(sizeof(char));
  Position *p = (Position*)pos;

  char *arr = (char*)malloc(sizeof(char) * 10);
  for(int i=1; i<10; i++)
    arr[i] = 0;

  int cnt = 0;
  for(int i=p->row; i<p->row+3; i++)
  {
    for(int j=p->col; j<p->col+3; j++)
    {
      if(grid[i][j] < 1 || grid[i][j] > 9)
        continue;
      else if(arr[grid[i][j]])
        continue;
      else
      {
        arr[grid[i][j]] = 1;
        cnt++;
      }
    }
  }

  free(arr);
  *ret = cnt == 9? 1: 0;
  return (void*)ret;

}

void *checkRow(void *pos)
{
  char *ret = (char*)malloc(sizeof(char));
  Position *p = (Position*)pos;

  char *arr = (char*)malloc(sizeof(char) * 10);
  for(int i=1; i<10; i++)
    arr[i] = 0;

  int cnt = 0;
  for(int j=0; j<9; j++)
  {
    if(grid[p->row][j] < 1 || grid[p->row][j] > 9)
      continue;
    else if(arr[grid[p->row][j]])
      continue;
    else
    {
      arr[grid[p->row][j]] = 1;
      cnt++;
    }
  }

  free(arr);
  *ret = cnt == 9? 1: 0;
  return (void*)ret;
}

void *checkColumn(void *pos)
{
  char *ret = (char*)malloc(sizeof(char));
  Position *p = (Position*)pos;

  char *arr = (char*)malloc(sizeof(char) * 10);
  for(int i=1; i<10; i++)
    arr[i] = 0;

  int cnt = 0;
  for(int i=0; i<9; i++)
  {
    if(grid[i][p->col] < 1 || grid[i][p->col] > 9)
      continue;
    else if(arr[grid[i][p->col]])
      continue;
    else
    {
      arr[grid[i][p->col]] = 1;
      cnt++;
    }
  }

  free(arr);
  *ret = cnt == 9? 1: 0;
  return (void*)ret;
}

#include "sudoku.h"

char **grid = NULL;

void initGrid(char ***grid_ptr)
{
  *grid_ptr = (char **)malloc(sizeof(char *) * 9);
  if (!*grid_ptr)
  {
    perror("malloc");
    exit(EXIT_FAILURE);
  }

  for (int i = 0; i < 9; i++)
  {
    (*grid_ptr)[i] = (char *)calloc(9, sizeof(char));
    if (!(*grid_ptr)[i])
    {
      perror("calloc");
      exit(EXIT_FAILURE);
    }
  }
}

void freeGrid(char **grid_ptr)
{
  for (int i = 0; i < 9; i++)
    free(grid_ptr[i]);
  free(grid_ptr);
}

void *checkColumn(void *arg)
{
  Position *p = (Position *)arg;

  char cells[9];
  for (int i = 0; i < 9; i++)
    cells[i] = grid[i][p->col];

  char *ret = (char *)malloc(sizeof(char));
  if (!ret)
  {
    perror("malloc");
    exit(EXIT_FAILURE);
  }

  char *seen = (char *)calloc(10, sizeof(char));
  if (!seen)
  {
    perror("calloc");
    exit(EXIT_FAILURE);
  }

  int cnt = 0;
  for (int k = 0; k < 9; k++)
  {
    int v = (int)cells[k];
    if (v < 1 || v > 9)
      continue;
    if (seen[v])
      continue;
    seen[v] = 1;
    cnt++;
  }

  free(seen);
  *ret = (cnt == 9) ? 1 : 0;
  return (void *)ret;
}

void *checkRow(void *arg)
{
  Position *p = (Position *)arg;

  char cells[9];
  for (int i = 0; i < 9; i++)
    cells[i] = grid[p->row][i];

  char *ret = (char *)malloc(sizeof(char));
  if (!ret)
  {
    perror("malloc");
    exit(EXIT_FAILURE);
  }

  char *seen = (char *)calloc(10, sizeof(char));
  if (!seen)
  {
    perror("calloc");
    exit(EXIT_FAILURE);
  }

  int cnt = 0;
  for (int j = 0; j < 9; j++)
  {
    int v = (int)cells[j];
    if (v < 1 || v > 9)
      continue;
    if (seen[v])
      continue;
    seen[v] = 1;
    cnt++;
  }

  free(seen);
  *ret = (cnt == 9) ? 1 : 0;
  return (void *)ret;
}

void *checkSubgrid(void *arg)
{
  Position *p = (Position *)arg;

  char *ret = (char *)malloc(sizeof(char));
  if (!ret)
  {
    perror("malloc");
    exit(EXIT_FAILURE);
  }

  char *seen = (char *)calloc(10, sizeof(char));
  if (!seen)
  { perror("calloc");
    exit(EXIT_FAILURE);
  }

  int cnt = 0;
  for (int i = p->row; i < p->row + 3; i++)
  {
    for (int j = p->col; j < p->col + 3; j++)
    {
      int v = (int)grid[i][j];
      if (v < 1 || v > 9)
        continue;
      if (seen[v])
        continue;
      seen[v] = 1;
      cnt++;
    }
  }

  free(seen);
  *ret = (cnt == 9) ? 1 : 0;
  return (void *)ret;
}

#include "sudoku.h"
#include <pthread.h>

int main()
{
  char **grid;
  initGrid(grid);

  for(int i=0; i<9; i++)
    for(int j=0; j<9; j++)
      scanf("%c", &grid[i][j]);

  pthread_t cthread, rthread;
  pthread_t gthread[9];

  Position pos = {0, 0};
  for(int i=0; i<9; i++)
  {
    pos.col = i;
    pthread_create(&cthread, NULL, checkColumn, &pos);
    pos.row = i;
    pthread_create(&rthread, NULL, checkRow, &pos);
  }



  freeGrid(grid);

  return 0;
}

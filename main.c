#include "sudoku.h"
#include <pthread.h>

char **flag = NULL;

int main()
{
  initGrid(&grid);
  flag = (char**)malloc(sizeof(char*) * 9);
  for(int i=0; i<9; i++)
    flag[i] = NULL;

  int num;
  for(int i=0; i<9; i++)
    for(int j=0; j<9; j++)
    {
      scanf("%d", &num);
      if(num >= 1 && num <= 9)
        grid[i][j] = num;
    }

  for(int i=0; i<9; i++)
  {
    for(int j=0; j<9; j++)
      printf("%c ", grid[i][j]+'0');
    printf("\n");
  }

  pthread_t cthread[9];
  pthread_t rthread[9];
  pthread_t gthread[9];

  Position pos[9];
  void *ret;

  // check for columns
  for(int i=0; i<9; i++)
  {
    pos[i].col = i;
    pthread_create(&cthread[i], NULL, checkColumn, &pos[i]);
  }

  for(int i=0; i<9; i++)
  {
    pthread_join(cthread[i], &ret);
    flag[i] = ((char*)ret);
    if(*(flag[i]) == 0)
      printf("error at column %d\n", i+1);
    free(ret);
  }

  // check for rows
  for(int i=0; i<9; i++)
  {
    pos[i].row = i;
    pthread_create(&rthread[i], NULL, checkRow, &pos[i]);
  }

  for(int i=0; i<9; i++)
  {
    pthread_join(rthread[i], &ret);
    flag[i] = ((char*)ret);
    if(*(flag[i]) == 0)
      printf("error at row %d\n", i+1);
    free(ret);
  }


  // check for subgrid
  pos[0].row = 0, pos[0].col = 0;
  pthread_create(&gthread[0], NULL, checkSubgrid, &pos[0]);
  pos[1].row = 0, pos[1].col = 3;
  pthread_create(&gthread[1], NULL, checkSubgrid, &pos[1]);
  pos[2].row = 0, pos[2].col = 6;
  pthread_create(&gthread[2], NULL, checkSubgrid, &pos[2]);
  pos[3].row = 3, pos[3].col = 0;
  pthread_create(&gthread[3], NULL, checkSubgrid, &pos[3]);
  pos[4].row = 3, pos[4].col = 3;
  pthread_create(&gthread[4], NULL, checkSubgrid, &pos[4]);
  pos[5].row = 3, pos[5].col = 6;
  pthread_create(&gthread[5], NULL, checkSubgrid, &pos[5]);
  pos[6].row = 6, pos[6].col = 0;
  pthread_create(&gthread[6], NULL, checkSubgrid, &pos[6]);
  pos[7].row = 6, pos[7].col = 3;
  pthread_create(&gthread[7], NULL, checkSubgrid, &pos[7]);
  pos[8].row = 6, pos[8].col = 6;
  pthread_create(&gthread[8], NULL, checkSubgrid, &pos[8]);

  for(int i=0; i<9; i++)
  {
    pthread_join(gthread[i], &ret);
    flag[i] = ((char*)ret);
    if(*(flag[i]) == 0)
      printf("error at subgrid %d\n", i+1);
    free(ret);
  }

  free(flag);
  freeGrid(grid);

  return 0;
}

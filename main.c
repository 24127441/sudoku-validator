#include "sudoku.h"
#include <pthread.h>

#define JOIN_AND_CHECK(thread, label, idx)                      \
  do {                                                          \
    void *_ret;                                                 \
    pthread_join((thread), &_ret);                              \
    char _ok = *(char *)_ret;                                   \
    free(_ret);                                                 \
    if (!_ok)                                                   \
    {                                                           \
      fprintf(stderr, "  Invalid " label " %d\n", (idx) + 1);   \
      valid = 0;                                                \
    }                                                           \
  } while (0)


int main()
{
  initGrid(&grid);

  int num;
  for (int i = 0; i < 9; i++)
    for (int j = 0; j < 9; j++)
    {
      if (scanf("%d", &num) != 1)
      {
        fprintf(stderr, "Error: expected 81 integers.\n");
        freeGrid(grid);
        return EXIT_FAILURE;
      }
      grid[i][j] = (num >= 1 && num <= 9) ? (char)num : 0;
    }

  printf("Input grid:\n");
  for (int i = 0; i < 9; i++)
  {
    for (int j = 0; j < 9; j++)
      printf("%d%c", (int)grid[i][j], j == 8 ? '\n' : ' ');
  }
  putchar('\n');

  pthread_t cthread[9], rthread[9], gthread[9];

  Position cpos[9], rpos[9], gpos[9];

  int valid = 1;

  for (int i = 0; i < 9; i++)
  {
    cpos[i].col = i;
    cpos[i].row = 0;
    pthread_create(&cthread[i], NULL, checkColumn, &cpos[i]);
  }
  for (int i = 0; i < 9; i++)
    JOIN_AND_CHECK(cthread[i], "column", i);

  for (int i = 0; i < 9; i++)
  {
    rpos[i].row = i;
    rpos[i].col = 0;
    pthread_create(&rthread[i], NULL, checkRow, &rpos[i]);
  }
  for (int i = 0; i < 9; i++)
    JOIN_AND_CHECK(rthread[i], "row", i);

  int idx = 0;
  for (int r = 0; r < 9; r += 3)
    for (int c = 0; c < 9; c += 3)
    {
      gpos[idx].row = r;
      gpos[idx].col = c;
      pthread_create(&gthread[idx], NULL, checkSubgrid, &gpos[idx]);
      idx++;
    }
  for (int i = 0; i < 9; i++)
    JOIN_AND_CHECK(gthread[i], "subgrid", i);

  printf("\nResult: the sudoku solution is %s.\n",
      valid ? "VALID" : "INVALID");

  freeGrid(grid);
  return valid ? EXIT_SUCCESS : EXIT_FAILURE;
}

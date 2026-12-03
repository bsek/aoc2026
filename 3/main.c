#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 141

char *grid[SIZE] = {NULL};

int readLine(const char *filename) {
  FILE *file = fopen(filename, "r");

  if (file == NULL)
    return 1;

  size_t capacity = 0;
  int count = 0;

  while (count < SIZE && getline(&grid[count], &capacity, file) != -1) {
    count++;
  }

  fclose(file);

  return 0;
}

int isTree(int x, int y) {
  if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
    return 0;
  }

  return grid[x][y] == '#';
}

int findSquares(int x, int y) {
  int num = 0;

  for (int s = 1; s < SIZE; s++) {
    if (x + s >= SIZE || y + s >= SIZE) {
      break;
    }
    if (grid[x + s][y] == '#' && grid[x][y + s] == '#' &&
        grid[x + s][y + s] == '#') {
      num++;
    }
  }

  return num;
}

void findTree() {
  int count = 0;

  for (int x = 0; x < SIZE; x++) {
    for (int y = 0; y < SIZE; y++) {
      if (isTree(x, y)) {
        count = count + findSquares(x, y);
      }
    }
  }

  printf("Total number of squares: %d\n", count);
}

int findRotatetSquares(int x, int y) {
  int num = 0;

  for (int dx = 1; dx < SIZE; dx++) {
    for (int dy = 0; dy < SIZE; dy++) {
      if (isTree(x + dx, y + dy) && isTree(x - dy, y + dx) &&
          isTree(x + dx - dy, y + dx + dy))
        num++;
    }
  }
  return num;
}

void findRotatedTree() {
  int count = 0;

  for (int x = 0; x < SIZE; x++) {
    for (int y = 0; y < SIZE; y++) {
      if (isTree(x, y)) {
        count = count + findRotatetSquares(x, y);
      }
    }
  }

  printf("Total number of rotated squares: %d\n", count);
}

int main(void) {
  readLine("input.txt");

  findTree();

  findRotatedTree();

  for (int i = 0; i < SIZE; i++)
    free(grid[i]);
}

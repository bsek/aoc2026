#include <memory.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLINES 2048
#define BUFSIZE 3
#define MAXNUM 1000

char INPUT[MAXLINES][BUFSIZE + 2];
int UNIQUE[MAXNUM];
int HIGHEST[3] = {-1, -1, -1};
int LOWEST[3] = {-1, -1, -1};

int actualCount = 0;

void readFile(const char *filename) {
  FILE *file = fopen(filename, "r");

  if (file == NULL) {
    perror("open");
    exit(1);
  }

  int count = 0;

  while (count < MAXLINES &&
         fgets(INPUT[count], sizeof(INPUT[count]), file) != NULL) {
    int element = atoi(INPUT[count]);
    UNIQUE[element]++;
    count++;
  }

  fclose(file);
}

void findMostCommonIds(void) {
  for (int i = 0; i < MAXNUM; i++) {
    if (UNIQUE[i] == 0) {
      continue;
    }

    for (int j = 0; j < 3; j++) {
      if (HIGHEST[j] == -1 || UNIQUE[i] > UNIQUE[HIGHEST[j]]) {

        for (int k = 2; k > j; k--) {
          HIGHEST[k] = HIGHEST[k - 1];
        }

        HIGHEST[j] = i;
        break;
      }
    }
  }

  long total = HIGHEST[0] * HIGHEST[1] * HIGHEST[2];

  printf("Part 1 Total: %ld\n", total);
}

void findLeastCommonIds(void) {
  for (int i = 0; i < MAXNUM; i++) {
    if (UNIQUE[i] == 0) {
      continue;
    }

    for (int j = 0; j < 3; j++) {
      if (LOWEST[j] == -1 || UNIQUE[i] < UNIQUE[LOWEST[j]]) {

        for (int k = 2; k > j; k--) {
          LOWEST[k] = LOWEST[k - 1];
        }

        LOWEST[j] = i;
        break;
      }
    }
  }

  long total = LOWEST[0] * LOWEST[1] * LOWEST[2];

  printf("Part 2 Total: %ld\n", total);
}

int main() {
  readFile("input.txt");
  findMostCommonIds();
  findLeastCommonIds();
}

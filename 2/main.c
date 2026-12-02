#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *line = NULL;

enum COLOR { r = 0, o = 1, y = 2, g = 3, b = 4, v = 5 };

int readLine(const char *filename) {
  FILE *file = fopen(filename, "r");

  if (file == NULL)
    return 1;

  size_t capacity = 0;

  if (getline(&line, &capacity, file) != -1) {
    printf("%s", line);
  }

  fclose(file);

  return 0;
}

void moveRobot() {
  int totalDistance = 0;
  int currentPos = r;

  for (int i = 0; line[i] != '\0'; i++) {
    int nextPos;

    switch (line[i]) {
    case 'g':
      nextPos = g;
      break;
    case 'o':
      nextPos = o;
      break;
    case 'r':
      nextPos = r;
      break;
    case 'y':
      nextPos = y;
      break;
    case 'b':
      nextPos = b;
      break;
    case 'v':
      nextPos = v;
      break;
    default:
      continue;
    }

    int distance = nextPos - currentPos;
    if (distance <= 0) {
      distance += 6;
    }
    totalDistance += distance;

    currentPos = nextPos;
  }

  printf("Total distance: %d\n", totalDistance);
}

int available[6] = {0};

void countColors() {
  for (int i = 0; line[i] != '\0'; i++) {
    switch (line[i]) {
    case 'g':
      available[g]++;
      break;
    case 'o':
      available[o]++;
      break;
    case 'r':
      available[r]++;
      break;
    case 'y':
      available[y]++;
      break;
    case 'b':
      available[b]++;
      break;
    case 'v':
      available[v]++;
      break;
    default:
      continue;
    }
  }
}

int findBestAvailable(int currentPos) {
  int i = currentPos;

  do {
    if (available[i] > 0) {
      return i;
    }
    i = (i == 0) ? 5 : i - 1;
  } while (i != currentPos);

  return -1;
}

void optimizeRobot() {
  int totalDistance = 0;
  int currentPos = r;
  int nextPos = 0;

  while ((nextPos = findBestAvailable(currentPos)) > -1) {
    int distance = nextPos - currentPos;
    if (distance <= 0) {
      distance += 6;
    }
    totalDistance += distance;

    currentPos = nextPos;
    available[currentPos]--;
  }

  printf("Optimized distance: %d\n", totalDistance);
}

int main(void) {
  readLine("input.txt");

  moveRobot();
  countColors();
  optimizeRobot();

  free(line);
}

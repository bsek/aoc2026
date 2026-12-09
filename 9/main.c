#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 140

char *lines[SIZE];

#define UNKNOWN 0x0F
#define UP (1 << 0)
#define RIGHT (1 << 1)
#define DOWN (1 << 2)
#define LEFT (1 << 3)
#define OBSTACLE 0x00

uint8_t shapes[SIZE][SIZE];

int readLine(const char *filename) {
  FILE *file = fopen(filename, "r");

  if (file == NULL)
    return 1;

  size_t capacity = 0;
  int line_count = 0;

  while (line_count < SIZE &&
         getline(&lines[line_count], &capacity, file) != -1) {
    line_count++;
  }

  fclose(file);

  return 0;
}

void parse_input() {
  for (int x = 0; x < SIZE; x++) {
    for (int y = 0; y < SIZE; y++) {
      switch (lines[x][y]) {
      case '.':
        shapes[x][y] = UNKNOWN;
        break;
      case '#':
        shapes[x][y] = OBSTACLE;
        break;
      case '|':
        shapes[x][y] = UP | DOWN;
        break;
      case 'J':
        shapes[x][y] = UP | LEFT;
        break;
      case 'L':
        shapes[x][y] = UP | RIGHT;
        break;
      case '-':
        shapes[x][y] = LEFT | RIGHT;
        break;
      case '7':
        shapes[x][y] = LEFT | DOWN;
        break;
      case 'F':
        shapes[x][y] = RIGHT | DOWN;
        break;
      }
    }
  }
}

int fill_spot(int x, int y) {
  bool fixed = false;

  uint8_t possible = UP | DOWN | RIGHT | LEFT;
  uint8_t required = 0;

  int dx[] = {-1, 0, 1, 0};
  int dy[] = {0, 1, 0, -1};

  uint8_t directions[] = {UP, RIGHT, DOWN, LEFT};
  uint8_t opposite[] = {DOWN, LEFT, UP, RIGHT};

  for (int i = 0; i < 4; i++) {
    int nx = x + dx[i];
    int ny = y + dy[i];

    if (nx < 0 || ny < 0 || nx >= SIZE || ny >= SIZE) {
      possible &= ~directions[i];
      continue;
    }

    uint8_t neighbor = shapes[nx][ny];

    if (neighbor == OBSTACLE) {
      possible &= ~directions[i];
    }

    if (neighbor == UNKNOWN) {
      continue;
    }

    if (neighbor & opposite[i]) {
      required |= directions[i];
    } else {
      possible &= ~directions[i];
    }
  }

  int num_possible = __builtin_popcount(possible);
  int num_required = __builtin_popcount(required);

  assert(num_possible >= 2);
  assert(num_required <= 2);
  assert((required & possible) == required);

  if (num_possible == 2) {
    shapes[x][y] = possible;
    fixed = true;
  } else if (num_required == 2) {
    shapes[x][y] = required;
    fixed = true;
  }

  return fixed ? 1 : 0;
}

int fill_grid() {
  int updates = 0;
  for (int x = 0; x < SIZE; x++) {
    for (int y = 0; y < SIZE; y++) {
      if (shapes[x][y] == UNKNOWN) {
        updates = updates + fill_spot(x, y);
      }
    }
  }
  return updates;
}

int get_base_time(uint8_t trace) {
  switch (trace) {
  case UP | DOWN:
    return 2;
  case LEFT | RIGHT:
    return 3;
  case DOWN | RIGHT:
    return 5;
  case LEFT | DOWN:
    return 7;
  case UP | RIGHT:
    return 11;
  case UP | LEFT:
    return 13;
  default:
    return 0;
  }
}

uint64_t calculate_time() {
  uint64_t sum = 0;
  for (int x = 0; x < SIZE; x++) {
    for (int y = 0; y < SIZE; y++) {
      int base_time = get_base_time(shapes[x][y]);
      int position_factor = 1 + x + (y * 1000);

      sum += base_time * position_factor;
    }
  }
  return sum;
}

int fill_continous_spot(int x, int y) {
  bool fixed = false;

  uint8_t possible = UP | DOWN | RIGHT | LEFT;
  uint8_t required = 0;

  int dx[] = {-1, 0, 1, 0};
  int dy[] = {0, 1, 0, -1};

  uint8_t directions[] = {UP, RIGHT, DOWN, LEFT};
  uint8_t opposite[] = {DOWN, LEFT, UP, RIGHT};

  for (int i = 0; i < 4; i++) {
    int nx = x + dx[i];
    int ny = y + dy[i];

    if (nx < 0 || ny < 0 || nx >= SIZE || ny >= SIZE) {
      possible &= ~directions[i];
      continue;
    }

    uint8_t neighbor = shapes[nx][ny];

    if (neighbor == OBSTACLE) {
      possible &= ~directions[i];
    }

    if (neighbor == UNKNOWN) {
      continue;
    }

    if (neighbor & opposite[i]) {
      required |= directions[i];
    } else {
      possible &= ~directions[i];
    }
  }

  int num_possible = __builtin_popcount(possible);
  int num_required = __builtin_popcount(required);

  assert(num_possible >= 2);
  assert(num_required <= 2);
  assert((required & possible) == required);

  if (num_possible == 2) {
    shapes[x][y] = possible;
    fixed = true;
  } else if (num_required == 2) {
    shapes[x][y] = required;
    fixed = true;
  }

  return fixed ? 1 : 0;
}

void fill_continous_grid(int x, int y, int prev_x, int prev_y) {
  if (fill_continous_spot(x, y)) {
    fill_continous_grid(x, y, x, y);
  }
}

int main(void) {
  readLine("input.txt");

  parse_input();

  int num_fixed = 0;
  do {
    num_fixed = fill_grid();
  } while (num_fixed > 0);

  uint64_t total_print_time = calculate_time();
  printf("Total print time: %lld\n", total_print_time);

  fill_continous_grid(0, 0, -1, -1);

  uint64_t total_continous_print_time = calculate_time();
  printf("Total continuous print time: %lld\n", total_continous_print_time);

  for (int i = 0; i < SIZE; i++)
    free(lines[i]);
}

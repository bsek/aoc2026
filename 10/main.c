#include "main.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void append_row(Map *map, const char *row) {
  int width = (int)strlen(row);

  if (map->height == 0)
    map->width = width;

  if (width != map->width) {
    fprintf(stderr, "Invalid row width\n");
    exit(EXIT_FAILURE);
  }

  size_t offset = (size_t)map->height * map->width;

  map->tiles = realloc(map->tiles, offset + map->width);

  memcpy(map->tiles + offset, row, width);

  for (int x = 0; x < width; x++) {
    if (row[x] == '@') {
      map->robots =
          realloc(map->robots, (map->robot_count + 1) * sizeof(Position));

      map->robots[map->robot_count++] = (Position){x, map->height};
    }
  }

  map->height++;
}

void append_map(Input *input, Map *map) {
  if (map->height == 0)
    return;

  input->maps = realloc(input->maps, (input->count + 1) * sizeof(Map));

  input->maps[input->count++] = *map;

  *map = (Map){0};
}

Input parse_input(const char *filename) {
  Input input = {0};
  Map map = {0};

  FILE *file = fopen(filename, "r");

  if (file == NULL)
    return input;

  char *line = NULL;
  size_t length = 0;
  size_t capacity = 0;

  int c;

  while ((c = fgetc(file)) != EOF) {
    if (c == '\r')
      continue;

    if (c == '\n') {
      if (length == 0) {
        append_map(&input, &map);
      } else {
        line[length] = '\0';
        append_row(&map, line);
        length = 0;
      }

      continue;
    }

    if (length + 1 >= capacity) {
      capacity = capacity ? capacity * 2 : 128;
      line = realloc(line, capacity);
    }

    line[length++] = (char)c;
  }

  if (ferror(file)) {
    fprintf(stderr, "Error reading input\n");
    exit(EXIT_FAILURE);
  }

  // Handle a final line without a newline.
  if (length > 0) {
    line[length] = '\0';
    append_row(&map, line);
  }

  append_map(&input, &map);

  free(line);

  return input;
}

int handle_robot(Map *map, Position robot_position) {
  Node queue[map->width * map->height];

  int dx[] = {0, 0, -1, 1};
  int dy[] = {-1, 1, 0, 0};
  int head = 0;
  int tail = 0;

  bool visited[map->width * map->height];
  memset(visited, 0, sizeof visited);

  int start_index = robot_position.y * map->width + robot_position.x;

  Node start_pos = {.positions[0] = start_index, .distance = 0};

  visited[start_index] = true;

  queue[tail++] = start_pos;

  while (head < tail) {
    Node current = queue[head++];

    int index = current.positions[0];
    if (map->tiles[index] == 'S') {
      return current.distance;
    }

    for (int i = 0; i < 4; i++) {
      int x = index % map->width;
      int y = index / map->width;

      int nx = x + dx[i];
      int ny = y + dy[i];

      if (nx < 0 || nx >= map->width || ny < 0 || ny >= map->height)
        continue;

      int nindex = ny * map->width + nx;

      if (map->tiles[nindex] != '#' && !visited[nindex]) {
        Node new_pos = {.positions[0] = nindex,
                        .distance = current.distance + 1};
        visited[nindex] = true;

        queue[tail++] = new_pos;
      }
    }
  }

  return -1;
}

uint64_t handle_map(Map *map) {
  uint64_t total_map_distance = 0;

  for (int i = 0; i < map->robot_count; i++) {
    total_map_distance += handle_robot(map, map->robots[i]);
  }

  return total_map_distance;
}

int handle_robots(Map *map) {
  int queue_size = map->width * map->height;
  Node *queue = malloc(sizeof(Node) * queue_size);

  int dx[] = {0, 0, -1, 1};
  int dy[] = {-1, 1, 0, 0};
  int head = 0;
  int tail = 0;

  HashSet visited;
  hashset_init(&visited, map->robot_count);

  Node start = {0};

  for (size_t i = 0; i < map->robot_count; i++) {
    Position p = map->robots[i];
    start.positions[i] = p.y * map->width + p.x;
  }

  hashset_insert(&visited, &start);

  queue[tail++] = start;

  while (head < tail) {
    Node current = queue[head++];

    bool all_safe = true;
    for (int r = 0; r < map->robot_count; r++) {
      int index = current.positions[r];
      if (map->tiles[index] != 'S') {
        all_safe = false;
        break;
      }
    }
    if (all_safe) {
      hashset_free(&visited);
      free(queue);
      return current.distance;
    }

    for (int i = 0; i < 4; i++) {
      Node new_pos = current;
      new_pos.distance = current.distance + 1;

      for (int r = 0; r < map->robot_count; r++) {
        int index = current.positions[r];

        int x = index % map->width;
        int y = index / map->width;

        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx < 0 || nx >= map->width || ny < 0 || ny >= map->height)
          continue;

        int nindex = ny * map->width + nx;
        if (map->tiles[nindex] != '#') {
          new_pos.positions[r] = nindex;
        }
      }

      if (hashset_insert(&visited, &new_pos)) {
        if (tail >= queue_size) {
          queue_size *= 2;
          Node *tmp = realloc(queue, sizeof(Node) * queue_size);

          if (!tmp) {
            free(queue);
            exit(EXIT_FAILURE);
          }

          queue = tmp;
        }

        queue[tail++] = new_pos;
      }
    }
  }

  hashset_free(&visited);
  free(queue);
  return -1;
}

int main(void) {
  Input input = parse_input("input.txt");

  uint64_t total_distance = 1;
  for (int i = 0; i < input.count; i++) {
    uint64_t distance = handle_map(&input.maps[i]);
    total_distance *= distance;
  }
  printf("Total distance: %lld\n", total_distance);

  // Part2:

  uint64_t part_2_total_distance = 1;
  for (int i = 0; i < input.count; i++) {
    uint64_t distance = handle_robots(&input.maps[i]);
    part_2_total_distance *= distance;
  }
  printf("Part 2 total distance: %lld\n", part_2_total_distance);
}

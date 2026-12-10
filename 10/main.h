#ifndef MAIN_H
#define MAIN_H

#include <stdbool.h>
#include <stddef.h>

#define UNKNOWN 0x0F
#define UP (1 << 0)
#define RIGHT (1 << 1)
#define DOWN (1 << 2)
#define LEFT (1 << 3)
#define OBSTACLE 0x00

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  int width;
  int height;
  char *tiles;

  Position *robots;
  size_t robot_count;
} Map;

typedef struct {
  Map *maps;
  size_t count;
} Input;

#define MAX_ROBOTS 16

typedef struct {
  int positions[MAX_ROBOTS];
  int distance;
} Node;

#define HASH_INITIAL_CAPACITY 1024
#define HASH_LOAD_FACTOR 0.7

typedef struct {
  Node *entries;
  bool *occupied;
  size_t capacity;
  size_t count;
  size_t robot_count;
} HashSet;

void hashset_init(HashSet *set, size_t robot_count);
bool hashset_insert(HashSet *set, const Node *node);
void hashset_free(HashSet *set);

#endif

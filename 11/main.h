#ifndef MAIN_H
#define MAIN_H

#include <stdbool.h>
#include <stddef.h>

#define HASH_INITIAL_CAPACITY 1024
#define HASH_LOAD_FACTOR 0.7

typedef struct {
  long *entries;
  bool *occupied;
  size_t capacity;
  size_t count;
} HashSet;

void hashset_init(HashSet *set);
bool hashset_insert(HashSet *set, long element);
void hashset_free(HashSet *set);

#endif

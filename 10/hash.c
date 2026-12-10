#include "main.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void hashset_resize(HashSet *set);

uint64_t hash_positions(const int *positions, size_t count) {
  uint64_t hash = 14695981039346656037ULL;

  for (size_t i = 0; i < count; i++) {
    uint32_t value = (uint32_t)positions[i];

    for (int j = 0; j < 4; j++) {
      hash ^= (value >> (j * 8)) & 0xFF;
      hash *= 1099511628211ULL;
    }
  }

  return hash;
}

bool same_state(const Node *a, const Node *b, size_t robot_count) {
  return memcmp(a->positions, b->positions, robot_count * sizeof(int)) == 0;
}

void hashset_init(HashSet *set, size_t robot_count) {
  set->capacity = HASH_INITIAL_CAPACITY;
  set->count = 0;
  set->robot_count = robot_count;

  set->entries = calloc(set->capacity, sizeof(Node));

  set->occupied = calloc(set->capacity, sizeof(bool));

  if (!set->entries || !set->occupied) {
    abort();
  }
}

bool hashset_insert(HashSet *set, const Node *node) {
  if ((set->count + 1) * 10 >= set->capacity * 7) {
    hashset_resize(set);
  }

  uint64_t hash = hash_positions(node->positions, set->robot_count);

  size_t index = hash % set->capacity;

  while (set->occupied[index]) {
    if (same_state(&set->entries[index], node, set->robot_count)) {
      return false;
    }

    index = (index + 1) % set->capacity;
  }

  set->entries[index] = *node;
  set->occupied[index] = true;
  set->count++;

  return true;
}

void hashset_free(HashSet *set) {
  free(set->entries);
  free(set->occupied);
}

void hashset_resize(HashSet *set) {
  Node *old_entries = set->entries;
  bool *old_occupied = set->occupied;
  size_t old_capacity = set->capacity;

  set->capacity *= 2;
  set->count = 0;

  set->entries = calloc(set->capacity, sizeof(Node));
  set->occupied = calloc(set->capacity, sizeof(bool));

  if (!set->entries || !set->occupied) {
    abort();
  }

  for (size_t i = 0; i < old_capacity; i++) {
    if (old_occupied[i]) {
      hashset_insert(set, &old_entries[i]);
    }
  }

  free(old_entries);
  free(old_occupied);
}

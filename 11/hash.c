#include "main.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void hashset_resize(HashSet *set);

// FNV-1a over the 8 bytes of the value
uint64_t hash_long(long value) {
  uint64_t hash = 14695981039346656037ULL;
  uint64_t v = (uint64_t)value;

  for (int j = 0; j < 8; j++) {
    hash ^= (v >> (j * 8)) & 0xFF;
    hash *= 1099511628211ULL;
  }

  return hash;
}

void hashset_init(HashSet *set) {
  set->capacity = HASH_INITIAL_CAPACITY;
  set->count = 0;

  set->entries = calloc(set->capacity, sizeof(long));

  set->occupied = calloc(set->capacity, sizeof(bool));

  if (!set->entries || !set->occupied) {
    abort();
  }
}

bool hashset_insert(HashSet *set, const long value) {
  if ((set->count + 1) * 10 >= set->capacity * 7) {
    hashset_resize(set);
  }

  uint64_t hash = hash_long(value);

  size_t index = hash % set->capacity;

  while (set->occupied[index]) {
    if (set->entries[index] == value) {
      return false;
    }

    index = (index + 1) % set->capacity;
  }

  set->entries[index] = value;
  set->occupied[index] = true;
  set->count++;

  return true;
}

void hashset_free(HashSet *set) {
  free(set->entries);
  free(set->occupied);
}

void hashset_resize(HashSet *set) {
  long *old_entries = set->entries;
  bool *old_occupied = set->occupied;
  size_t old_capacity = set->capacity;

  set->capacity *= 2;
  set->count = 0;

  set->entries = calloc(set->capacity, sizeof(long));
  set->occupied = calloc(set->capacity, sizeof(bool));

  if (!set->entries || !set->occupied) {
    abort();
  }

  for (size_t i = 0; i < old_capacity; i++) {
    if (old_occupied[i]) {
      hashset_insert(set, old_entries[i]);
    }
  }

  free(old_entries);
  free(old_occupied);
}

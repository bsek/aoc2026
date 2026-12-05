#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 3953

char *lines[SIZE] = {NULL};
char *combined = NULL;

int readLine(const char *filename) {
  FILE *file = fopen(filename, "r");

  if (file == NULL)
    return 1;

  size_t capacity = 0;
  int count = 0;

  while (count < SIZE && getline(&lines[count], &capacity, file) != -1) {
    count++;
  }

  fclose(file);

  return 0;
}

int map[256] = {0};

int countValue() {
  int value = 0;
  for (int i = 0; i < 256; i++) {
    value += map[i];
  }
  return value;
}

bool checkPattern(char *line, char character, int interval, int offset) {
  int len = strlen(line);
  for (int i = offset; i < len; i += interval) {
    if (line[i] != character && line[i] != '?' && line[i] != '\n') {
      return false;
    }
  }

  return true;
}

int shortestPattern(char *line) {
  // Check for only one or zero character

  int len = strlen(line);

  for (int i = 0; i < len; i++) {
    char c = line[i];
    if (c >= 'a' && c <= 'z') {
      map[c] = map[c] + 1;
    }
  }

  int characterCount = 0;
  if (countValue() <= 1) {
    characterCount = 1;
  }

  // Find patterns
  if (characterCount == 0) {
    for (int interval = 1; interval <= len; interval++) {
      bool ok = true;
      for (int i = 0; i < len; i++) {
        if (line[i] != '?' && line[i] != '\n') {
          if (!checkPattern(line, line[i], interval, i % interval)) {
            ok = false;
            break;
          }
        }
      }
      if (ok) {
        characterCount = interval;
        break;
      }
    }
  }

  // printf("Pattern: %s CharacterCount: %d\n", line, characterCount);

  return characterCount;
}

int findPatterns() {
  int count = 0;

  // Iterate lines
  for (int l = 0; l < SIZE; l++) {
    memset(map, 0, sizeof(map));
    count += shortestPattern(lines[l]);
  }

  return count;
}

int main(void) {
  readLine("input.txt");

  int value = findPatterns();

  printf("Total number of instructions: %d\n", value);

  int length = 0;

  for (int i = 0; i < SIZE; i++) {
    length += strlen(lines[i]);
  }

  combined = malloc(length + 1);
  combined[0] = '\0';

  for (int i = 0; i < SIZE; i++) {
    char *newline = strchr(lines[i], '\n');

    if (newline != NULL) {
      *newline = '\0';
    }

    strcat(combined, lines[i]);
  }

  value = shortestPattern(combined);

  printf("Total number of combined instructions: %d\n", value);

  for (int i = 0; i < SIZE; i++)
    free(lines[i]);
}

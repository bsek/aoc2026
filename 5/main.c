#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 9

char *lines[SIZE] = {NULL};

enum OPERATION { APPEND, MULTIPLY, DIVIDE, REPLACE, OCTAL, REMOVE };

typedef struct {
  enum OPERATION operation;
  int arg1;
  int arg2;
} Button;

Button buttons[9];

#define SET_CAPACITY 1000

typedef struct {
  long long values[SET_CAPACITY];
  size_t count;
} Set;

bool setContains(const Set *set, long long value) {
  for (size_t i = 0; i < set->count; i++) {
    if (set->values[i] == value) {
      return true;
    }
  }

  return false;
}

bool setAdd(Set *set, long long value) {
  if (setContains(set, value)) {
    return false;
  }

  if (set->count >= SET_CAPACITY) {
    return false;
  }

  set->values[set->count++] = value;
  return true;
}

long long setSum(const Set *set) {
  long long sum = 0;

  for (size_t i = 0; i < set->count; i++) {
    sum += set->values[i];
  }

  return sum;
}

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

void parseInput() {
  char *token = strtok(lines[0], "[] \n\0");

  int count = 0;

  while (token != NULL && count < 9) {
    // printf("%s\n", token);

    if (strstr(token, "->")) {
      buttons[count].operation = REPLACE;
      buttons[count].arg1 = strtol(token, NULL, 10);
      buttons[count].arg2 = strtol(token + 3, NULL, 10);
      // printf(" replace arg1: %d arg2: %d\n", buttons[count].arg1,
      // buttons[count].arg2);
    } else if (token[0] == '/') {
      buttons[count].operation = DIVIDE;
      buttons[count].arg1 = strtol(token + 1, NULL, 10);
      // printf(" devide arg1: %d\n", buttons[count].arg1);
    } else if (strcmp(token, "oct") == 0) {
      buttons[count].operation = OCTAL;
      // printf(" octal\n");
    } else if (strcmp(token, "bksp") == 0) {
      buttons[count].operation = REMOVE;
      // printf(" remove\n");
    } else if (strstr(token, "*")) {
      buttons[count].operation = MULTIPLY;
      buttons[count].arg1 = strtol(token + 1, NULL, 10);
      // printf(" multiply arg1: %d\n", buttons[count].arg1);
    } else if (strlen(token) == 1) {
      buttons[count].operation = APPEND;
      buttons[count].arg1 = strtol(token, NULL, 10);
    }
    token = strtok(NULL, "[] ");
    count++;
  }

  for (int i = 0; i < SIZE; i++) {
    printf("Button %d: operation=%d, arg1=%d, arg2=%d\n", i,
           buttons[i].operation, buttons[i].arg1, buttons[i].arg2);
  }
}

long long performOperation(int pos, long long input) {
  switch (buttons[pos].operation) {
  case REPLACE: {
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%lld", input);
    int len = strlen(buffer);
    for (int i = 0; i < len; i++) {
      if (buffer[i] == buttons[pos].arg1 + '0') {
        buffer[i] = buttons[pos].arg2 + '0';
      }
    }
    return strtoll(buffer, NULL, 10);
  }
  case MULTIPLY:
    return input * buttons[pos].arg1;
  case DIVIDE:
    return input / buttons[pos].arg1;
  case APPEND:
    return input * 10 + buttons[pos].arg1;
  case OCTAL: {
    long long result = 0;
    long long position = 1;

    while (input > 0) {
      result += (input % 8) * position;
      input /= 8;
      position *= 10;
    }

    return result;
  }
  case REMOVE:
    return input / 10;
  }
  return 0;
}

long long calculateThreeButtonValues() {
  Set visited = {0};

  for (int b1 = 0; b1 < SIZE; b1++) {
    long long value1 = 0, value2 = 0, value3 = 0;
    value1 = performOperation(b1, 0);
    setAdd(&visited, value1);
    for (int b2 = 0; b2 < SIZE; b2++) {
      value2 = performOperation(b2, value1);
      setAdd(&visited, value2);
      for (int b3 = 0; b3 < SIZE; b3++) {
        value3 = performOperation(b3, value2);
        setAdd(&visited, value3);
      }
    }
  }

  return setSum(&visited);
}

void explore(long long value, bool *visited) {
  for (int i = 0; i < SIZE; i++) {
    long long num = performOperation(i, value);
    if (num < 10000 && visited[num] == false) {
      visited[num] = true;
      explore(num, visited);
    }
  }
}

long long calculateAllValues() {
  bool visited[10000] = {0};

  explore(0, visited);

  long long retValue = 0;
  for (int i = 0; i < 10000; i++) {
    if (visited[i]) {
      retValue += i;
    }
  }

  return retValue;
}

int main(void) {
  readLine("input.txt");

  parseInput();

  printf("Total three button value: %lld\n", calculateThreeButtonValues());

  printf("Total all value: %lld\n", calculateAllValues());

  for (int i = 0; i < SIZE; i++)
    free(lines[i]);
}

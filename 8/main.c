#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PASSWORD_START 1679
#define PASSWORD_LENGTH 16

// const char *seed = "abcde";
// #define PASSWORD_START 60
// #define PASSWORD_LENGTH 8
const char *seed = "snfmqphd";

char line[PASSWORD_START + PASSWORD_LENGTH + 100];

char *read_reverse(int start, int length) {
  char *p = malloc(sizeof(char) * length + 1);
  p[length] = '\0';
  for (int i = start + length - 1, j = 0; j < length; i--, j++) {
    p[j] = line[i];
  }
  return p;
}

uint64_t calculate_string_length(uint64_t step) {
  // Trekanttall
  uint64_t size = 8 + (((step) * (step + 1)) / 2);
  return size;
}

uint64_t calculate_step_number(uint64_t length) {
  // Andregradsligning....
  int seed_length = strlen(seed);
  return ceil((-1 + sqrt(1 + 8 * (length - seed_length))) / 2);
}

uint64_t calculate_source_index(uint64_t previous_length, uint64_t step,
                                uint64_t index) {
  uint64_t offset = index - previous_length;

  uint64_t index_start = step - 1;
  uint64_t index_end = index_start + step - 1;

  return index_end - offset;
}

char find_character(uint64_t index) {
  if (index < strlen(seed)) {
    return seed[index];
  }

  uint64_t step_number = calculate_step_number(index + 1);
  uint64_t previous_length = calculate_string_length(step_number - 1);
  uint64_t source_index =
      calculate_source_index(previous_length, step_number, index);

  return find_character(source_index);
}

int main(void) {
  strcpy(line, seed);

  int max_length = PASSWORD_LENGTH + PASSWORD_START + 2;
  int current_pos = 0;
  int current_length = 1;

  do {
    char *reverse = read_reverse(current_pos, current_pos + 1);
    strcat(line, reverse);

    //    printf("Current string: %s\n", line);

    free(reverse);
    current_pos++;

    current_length = strlen(line);
  } while (current_length < max_length);

  printf("Password is: ");
  for (int i = PASSWORD_START - 1; i < PASSWORD_START + PASSWORD_LENGTH - 1;
       i++) {
    printf("%c", line[i]);
  }
  printf("\n");

  // Del 2:

  uint64_t password_position = PASSWORD_START + 100000000000000;
  uint64_t steps_needed = calculate_step_number(password_position);
  uint64_t string_length = calculate_string_length(steps_needed);

  printf("Steps needed: %lld, string length: %lld\n", steps_needed,
         string_length);

  printf("Password at position %lld: ", password_position);
  for (int i = 0; i < PASSWORD_LENGTH; i++) {
    printf("%c", find_character(password_position + i - 1));
  }
  printf("\n");
}

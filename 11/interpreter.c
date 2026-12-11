
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "instruction.h"
#include "main.h"

static Instruction *instructions = NULL;
static size_t instruction_count = 0;

void append_instruction(Instruction instruction) {
  Instruction *tmp =
      realloc(instructions, (instruction_count + 1) * sizeof(Instruction));

  if (!tmp) {
    perror("realloc");
    exit(EXIT_FAILURE);
  }

  instructions = tmp;
  instructions[instruction_count++] = instruction;
}

size_t find_predecessors(Instruction *instruction, long result,
                         long predecessors[]) {
  size_t num_predecessors = 0;
  long acc = 0;

  switch (instruction->operation) {

  case OP_ADD:
    acc = result - instruction->value;
    break;

  case OP_REVERSE_SUBTRACT:
    acc = instruction->value - result;
    break;
  }

  if ((instruction->condition == COND_LESS &&
       (acc < instruction->condition_value)) ||
      ((instruction->condition == COND_GREATER &&
        (acc > instruction->condition_value)))) {
    predecessors[num_predecessors++] = acc;
  } else if (instruction->condition == COND_NONE) {
    predecessors[num_predecessors++] = acc;
  }

  if (instruction->condition != COND_NONE) {
    if ((instruction->condition == COND_LESS &&
         result >= instruction->condition_value) ||
        (instruction->condition == COND_GREATER &&
         result <= instruction->condition_value)) {
      predecessors[num_predecessors++] = result;
    }
  }

  return num_predecessors;
}

long count_valid_locations() {
  long final_value = 2026;
  long count = 0;

  long *current_result = malloc(sizeof(long) * 2);
  current_result[0] = final_value;
  int current_count = 1;
  int current_size = 2;
  long *next_result = malloc(sizeof(long) * 2);
  int next_count = 0;
  int next_size = 2;

  for (size_t i = instruction_count; i > 0; i--) {
    next_count = 0;
    HashSet seen;
    hashset_init(&seen);
    for (int j = 0; j < current_count; j++) {
      long predecessors[2];
      int num_found = find_predecessors(&instructions[i - 1], current_result[j],
                                        predecessors);
      for (int k = 0; k < num_found; k++) {
        if (hashset_insert(&seen, predecessors[k])) {
          if (next_count >= next_size) {
            long *temp = realloc(next_result, sizeof(long) * (next_size * 2));
            if (temp == NULL) {
              perror("realloc");
              exit(EXIT_FAILURE);
            }
            next_result = temp;
            next_size *= 2;
          }

          next_result[next_count++] = predecessors[k];
        }
      }
    }
    hashset_free(&seen);
    long *temp = current_result;
    current_result = next_result;
    next_result = temp;
    current_count = next_count;

    int temp_size = current_size;
    current_size = next_size;
    next_size = temp_size;
  }
  free(current_result);
  free(next_result);
  count = current_count;
  return count;
}

long execute_program(long initial_value) {
  long acc = initial_value;

  for (size_t i = 0; i < instruction_count; i++) {
    Instruction *instruction = &instructions[i];

    // Check condition
    if (instruction->condition == COND_LESS &&
        !(acc < instruction->condition_value))
      continue;

    if (instruction->condition == COND_GREATER &&
        !(acc > instruction->condition_value))
      continue;

    // Execute operation
    switch (instruction->operation) {

    case OP_ADD:
      acc = acc + instruction->value;
      break;

    case OP_REVERSE_SUBTRACT:
      acc = instruction->value - acc;
      break;
    }
  }

  return acc;
}

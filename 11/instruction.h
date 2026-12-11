#ifndef INSTRUCTION_H
#define INSTRUCTION_H

typedef enum { OP_ADD, OP_REVERSE_SUBTRACT } Operation;

typedef enum { COND_NONE, COND_LESS, COND_GREATER } ConditionType;

typedef struct {
  Operation operation;
  long value;

  ConditionType condition;
  long condition_value;
} Instruction;

void append_instruction(Instruction instruction);
long execute_program(long initial_value);

#endif

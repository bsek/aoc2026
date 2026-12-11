%{
#include <stdio.h>
#include "instruction.h"

int yylex(void);
void yyerror(const char *message);
%}

%code requires {
    #include "instruction.h"
}

%union {
    long number;
    Instruction instruction;
    struct {
        ConditionType type;
        long value;
    } condition;
}

%token ACC IF EOL
%token <number> NUMBER

%type <instruction> assignment
%type <condition> condition

%%

program:
      %empty
    | program line
    ;

line:
      assignment condition EOL
      {
          $1.condition = $2.type;
          $1.condition_value = $2.value;

          append_instruction($1);
      }
    | EOL
    ;

assignment:
      ACC '=' ACC '+' NUMBER
      {
          $$.operation = OP_ADD;
          $$.value = $5;
      }
    | ACC '=' NUMBER '-' ACC
      {
          $$.operation = OP_REVERSE_SUBTRACT;
          $$.value = $3;
      }
    ;

condition:
      %empty
      {
          $$.type = COND_NONE;
          $$.value = 0;
      }
    | IF ACC '<' NUMBER
      {
          $$.type = COND_LESS;
          $$.value = $4;
      }
    | IF ACC '>' NUMBER
      {
          $$.type = COND_GREATER;
          $$.value = $4;
      }
    ;

%%

void yyerror(const char *message)
{
    fprintf(stderr, "Parser error: %s\n", message);
}

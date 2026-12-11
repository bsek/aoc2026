#include <stdio.h>
#include <stdlib.h>

int yyparse(void);
long execute_program(long initial_value);

long count_valid_locations();

int main(void) {
  if (yyparse() != 0) {
    fprintf(stderr, "Parsing failed\n");
    return EXIT_FAILURE;
  }

  long result = execute_program(2026);

  printf("Location ID: %ld\n", result);

  // part 2:
  printf("Valid locations: %ld\n", count_valid_locations());

  return EXIT_SUCCESS;
}

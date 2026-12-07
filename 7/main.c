#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 805

char *lines[SIZE] = {NULL};

double matrix[SIZE][SIZE * 2 + 2] = {0};

enum Relation { UNKNOWN, AT, BETWEEN, FROM };

typedef struct Node {
  char name[7];
  int x;
  int y;
  int calculated;
} Node;

typedef struct Instruction {
  enum Relation relation;
  Node *target;
  Node *neighbours[2];
  int dx;
  int dy;
} Instruction;

int node_count = 0;
int line_count = 0;

Node nodes[SIZE * 2] = {0};
Instruction instructions[SIZE] = {0};

int readLine(const char *filename) {
  FILE *file = fopen(filename, "r");

  if (file == NULL)
    return 1;

  size_t capacity = 0;
  line_count = 0;

  while (line_count < SIZE &&
         getline(&lines[line_count], &capacity, file) != -1) {
    line_count++;
  }

  fclose(file);

  return 0;
}
int find_or_create_node(const char *name) {
  for (int i = 0; i < node_count; i++) {
    if (strcmp(nodes[i].name, name) == 0) {
      return i;
    }
  }

  strcpy(nodes[node_count].name, name);
  return node_count++;
}

void parse_input() {
  for (int i = 0; i < line_count; i++) {
    char *token = strtok(lines[i], " \n");
    printf("Node: %s", token);

    int node_index = find_or_create_node(token);
    Instruction *instruction = &instructions[i];
    instruction->target = &nodes[node_index];

    token = strtok(NULL, " \n");

    token = strtok(NULL, " \n");
    printf(" Verb: %s\n", token);

    if (strcmp(token, "between") == 0) {
      token = strtok(NULL, " \n");
      const char *a = token;
      token = strtok(NULL, " \n");
      token = strtok(NULL, " \n");
      const char *b = token;

      int index_a = find_or_create_node(a);
      int index_b = find_or_create_node(b);

      instruction->neighbours[0] = &nodes[index_a];
      instruction->neighbours[1] = &nodes[index_b];
      instruction->relation = BETWEEN;

      printf("A: %s, B: %s\n", a, b);
    } else if (strcmp(token, "at") == 0) {
      char *xs = strtok(NULL, ",\n");
      char *ys = strtok(NULL, ",\n");
      int x = strtol(xs, NULL, 10);
      int y = strtol(ys, NULL, 10);
      nodes[node_index].x = x;
      nodes[node_index].y = y;
      nodes[node_index].calculated = true;
      instruction->relation = AT;
      printf("x,y: %d,%d\n", x, y);
    } else {
      int x, y;
      sscanf(token, "%d,%d", &x, &y);

      instruction->dx = x;
      instruction->dy = y;
      instruction->relation = FROM;

      printf("x,y: %d,%d\n", x, y);

      char *adverb = strtok(NULL, " \n");
      char *node = strtok(NULL, " \n");
      printf("node: %s\n", node);

      int index_a = find_or_create_node(node);
      instruction->neighbours[0] = &nodes[index_a];

      printf("x,y: %d,%d from: %s\n", x, y, node);
    }
  }
}

void calculate_coordinates(Node *node) {
  if (node->calculated) {
    return;
  }

  Instruction *instruction = NULL;

  for (int i = 0; i < line_count; i++) {
    if (instructions[i].target == node) {
      instruction = &instructions[i];

      if (instruction == NULL) {
        return;
      }

      if (instruction->relation == UNKNOWN) {
        return;
      }

      for (int i = 0; i < 2; i++) {
        if (instruction->neighbours[i] != NULL) {
          calculate_coordinates(instruction->neighbours[i]);
        }
      }

      if (instruction->relation == BETWEEN) {
        if (instruction->neighbours[0]->calculated &&
            instruction->neighbours[1]->calculated) {
          node->x =
              (instruction->neighbours[0]->x + instruction->neighbours[1]->x) /
              2;
          node->y =
              (instruction->neighbours[0]->y + instruction->neighbours[1]->y) /
              2;
          node->calculated = true;
        }
      } else if (instruction->relation == FROM &&
                 instruction->neighbours[0]->calculated) {
        node->x = (instruction->neighbours[0]->x) + instruction->dx;
        node->y = (instruction->neighbours[0]->y) + instruction->dy;
        node->calculated = true;
      }
    }
  }
}

bool try_calculate(Instruction *instruction) {
  Node *target = instruction->target;
  Node *a = instruction->neighbours[0];
  Node *b = instruction->neighbours[1];

  if (instruction->relation == FROM) {
    if (!target->calculated && a->calculated) {
      target->x = a->x + instruction->dx;
      target->y = a->y + instruction->dy;
      target->calculated = true;
      return true;
    } else if (target->calculated && !a->calculated) {
      // Beregn a ut fra target og forskyvningen.
      a->x = target->x - instruction->dx;
      a->y = target->y - instruction->dy;
      a->calculated = true;
      return true;
    }
  } else if (instruction->relation == BETWEEN) {
    if (!target->calculated && a->calculated && b->calculated) {
      target->x = (a->x + b->x) / 2;
      target->y = (a->y + b->y) / 2;
      target->calculated = true;
      return true;
    } else if (target->calculated && !a->calculated && b->calculated) {
      a->x = 2 * target->x - b->x;
      a->y = 2 * target->y - b->y;
      a->calculated = true;
      return true;
    } else if (target->calculated && a->calculated && !b->calculated) {
      b->x = 2 * target->x - a->x;
      b->y = 2 * target->y - a->y;
      b->calculated = true;
      return true;
    }
  }

  return false;
}

void build_matrix() {
  for (int i = 0; i < line_count; i++) {
    Instruction *instruction = &instructions[i];
    int target_index = instruction->target - nodes;

    if (instruction->relation == AT) {
      matrix[i][target_index] += 1;
      matrix[i][node_count] += instruction->target->x;
      matrix[i][node_count + 1] = instruction->target->y;
    } else if (instruction->relation == FROM) {
      int a_index = instruction->neighbours[0] - nodes;
      matrix[i][target_index] += 1;
      matrix[i][a_index] += -1;
      matrix[i][node_count] = instruction->dx;
      matrix[i][node_count + 1] = instruction->dy;
    } else if (instruction->relation == BETWEEN) {
      int a_index = instruction->neighbours[0] - nodes;
      int b_index = instruction->neighbours[1] - nodes;
      matrix[i][target_index] += 2;
      matrix[i][a_index] += -1;
      matrix[i][b_index] += -1;
    }
  }
}

void gauss_jordan() {
  int rows = line_count;
  int cols = node_count + 2;
  int pivot_row = 0;

  for (int col = 0; col < node_count; col++) {
    // Finn en egnet pivotrad.
    // Bytt om rader om nødvendig.
    // Normaliser pivotraden.
    // Eliminer kolonnen fra alle andre rader.
    // Øk pivot_row.
  }
}

void extract_coordinates() {}

int main(void) {
  readLine("input.txt");

  parse_input();
  int shovel_index = find_or_create_node("SHOVEL");

  // Forsøk 1
  // calculate_coordinates(&nodes[shovel_index]);
  bool changed;
  int iterations = 0;

  // Forsøk 2
  do {
    changed = false;
    iterations++;

    for (int i = 0; i < line_count; i++) {
      if (try_calculate(&instructions[i])) {
        changed = true;
      }
    }
  } while (changed);

  printf("SHOVEL: %d,%d\n", nodes[shovel_index].x, nodes[shovel_index].y);
  const char *names[] = {"X",      "WJB",  "FFQ", "SGVMND", "PCPGM",
                         "BPHQQB", "FDKC", "HP",  "BMKPGM", "DPRDB",
                         "SWF",    "PM",   "DC",  "VMGG",   "QQP"};

  for (int i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
    Node *n = &nodes[find_or_create_node(names[i])];

    printf("%-7s calculated: %d, (%d,%d)\n", n->name, n->calculated, n->x,
           n->y);
  }
  printf("Iterations: %d\n", iterations);

  int calculated = 0;
  int unknown = 0;
  for (int i = 0; i < node_count; i++) {
    if (nodes[i].calculated) {
      calculated++;
    }
  }

  printf("Known relations calculated : %d of %d\n", calculated,
         node_count - unknown);
  int x_index = find_or_create_node("X");

  if (nodes[x_index].calculated) {
    printf("X: %d,%d\n", nodes[x_index].x, nodes[x_index].y);
  } else {
    printf("X is still unknown\n");
  }

  // Gauss eliminasjon.....

  build_matrix();
  gauss_jordan();

  for (int i = 0; i < SIZE; i++)
    free(lines[i]);
}

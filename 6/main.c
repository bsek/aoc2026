#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 1574
#define NODES 2027

char *lines[SIZE] = {NULL};

typedef struct Node {
  int neighbour_count;
  struct Node *neighours[4];
  int id;
  int x;
  int y;
  int visited;
} Node;

Node nodes[NODES] = {0};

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

int max_number() {
  int max = 0;
  for (int i = 0; i < SIZE; i++) {
    char *token = strtok(lines[i], "-,\n");
    while (token != NULL) {
      int num = strtol(token, NULL, 10);
      if (num > max) {
        max = num;
      }
      token = strtok(NULL, "-,\n");
    }
  }
  return max;
}

void parse_input() {
  for (int i = 0; i < SIZE; i++) {
    char *token = strtok(lines[i], "-");

    // printf("Node: %s\n", token);

    int node_id = strtol(token, NULL, 10);

    if (nodes[node_id].id == 0)
      nodes[node_id].id = node_id;

    token = strtok(NULL, ",\n");

    while (token != NULL) {
      // printf("Neighbour: %s\n", token);
      int neighbour_id = strtol(token, NULL, 10);

      if (nodes[neighbour_id].id == 0) {
        nodes[neighbour_id].id = neighbour_id;
      }

      nodes[node_id].neighours[nodes[node_id].neighbour_count] =
          &nodes[neighbour_id];
      nodes[node_id].neighbour_count++;
      nodes[neighbour_id].neighours[nodes[neighbour_id].neighbour_count] =
          &nodes[node_id];

      nodes[neighbour_id].neighbour_count++;
      token = strtok(NULL, ",\n");
    }
  }
}

int find_first_corner() {
  for (int i = 0; i < NODES; i++) {
    if (nodes[i].neighbour_count == 2) {
      return i;
    }
  }
  return -1;
}

int find_next_corner(Node *next_node, Node *prev_node, int steps,
                     int max_steps) {
  if (steps == max_steps) {
    return next_node->id;
  }

  if (next_node->neighbour_count == 2) {
    return steps;
  }

  for (int i = 0; i < next_node->neighbour_count; i++) {
    if (next_node->neighours[i] != prev_node) {
      if (next_node->neighours[i]->neighbour_count < 4) {
        return find_next_corner(next_node->neighours[i], next_node, steps + 1,
                                max_steps);
      }
    }
  }

  return -1;
}

bool are_neighbours(Node *a, Node *b) {
  for (int i = 0; i < a->neighbour_count; i++) {
    if (a->neighours[i] == b) {
      return true;
    }
  }

  return false;
}

int walk_graph(Node *next_node, Node *prev_node) {
  for (int i = 0; i < next_node->neighbour_count; i++) {
    bool is_neighbour = false;
    // do not walk backwards
    if (next_node->neighours[i] == prev_node) {
      continue;
    }

    for (int j = 0; j < prev_node->neighbour_count; j++) {
      // do not walk backwards
      if (prev_node->neighours[j] == next_node) {
        continue;
      }
      if (are_neighbours(next_node->neighours[i], prev_node->neighours[j])) {
        is_neighbour = true;
        break;
      }
    }
    if (!is_neighbour) {
      return next_node->neighours[i]->id;
    }
  }

  return -1;
}

void traverse_graph() {
  int corner_id = find_first_corner();
  int graph_width =
      find_next_corner(nodes[corner_id].neighours[0], &nodes[corner_id], 1, -1);

  printf("Edge width: %d\n", graph_width);

  int middle_edge_id = find_next_corner(nodes[corner_id].neighours[0],
                                        &nodes[corner_id], 1, graph_width / 2);

  printf("Middle id:%d\n", middle_edge_id);

  int next_correct_id = -1;
  for (int i = 0; i < nodes[middle_edge_id].neighbour_count; i++) {
    Node *node = &nodes[middle_edge_id];
    if (node->neighours[i]->neighbour_count == 4) {
      next_correct_id = node->neighours[i]->id;
    }
  }

  int middle_id = -1;
  int previous_node_id = middle_edge_id;

  for (int i = 1; i < graph_width / 2; i++) {
    int id = walk_graph(&nodes[next_correct_id], &nodes[previous_node_id]);
    previous_node_id = next_correct_id;
    next_correct_id = id;
  }

  middle_id = next_correct_id;

  printf("Middel id: %d \n", middle_id);
}

void follow_column(Node *current, Node *previous) {
  current->x = previous->x;
  current->y = previous->y + 1;
  current->visited = true;
  int next_id = -1;
  if ((next_id = walk_graph(current, previous)) != -1) {
    follow_column(&nodes[next_id], current);
  }
}

void follow_edge(Node *node, Node *prev_node) {
  node->x = prev_node->x + 1;
  node->y = prev_node->y;
  node->visited = true;

  int next_id = walk_graph(node, prev_node);
  if (next_id > -1) {
    Node *next_node = &nodes[next_id];

    follow_edge(next_node, node);
  }

  for (int i = 0; i < node->neighbour_count; i++) {
    // Vi vet vi bare har 3 naboer, så dra til den som ikke er fram eller
    // tilbake
    if (node->neighours[i]->id != next_id && node->neighours[i] != prev_node) {
      follow_column(node->neighours[i], node);
    }
  }
}

void visit_all() {
  int corner_id = find_first_corner();
  Node *first_corner_node = &nodes[corner_id];
  first_corner_node->x = 0;
  first_corner_node->y = 0;
  first_corner_node->visited = true;

  follow_edge(first_corner_node->neighours[0], first_corner_node);

  follow_column(first_corner_node->neighours[1], first_corner_node);
}

void transform_coordinates(Node *node, int matrix[3][3]) {
  int vector[3] = {node->x, node->y, 1};
  int result[3] = {0};

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      result[i] += matrix[i][j] * vector[j];
    }
  }

  node->x = result[0];
  node->y = result[1];
}

int main(void) {
  readLine("input.txt");

  // printf("Max id: %d", max_number());

  parse_input();

  // part 1:
  // traverse_graph();

  // part 2:
  visit_all();
  int visited_count = 0;
  int total_count = 0;

  for (int i = 0; i < NODES; i++) {
    if (nodes[i].neighbour_count > 0) {
      total_count++;

      if (nodes[i].visited) {
        visited_count++;
      }
    }
  }

  printf("Visited: %d / %d\n", visited_count, total_count);

  // Kjente koordinater
  //
  // The light with ID 1 goes at coordinates 47,30.
  // The light with ID 2 goes at coordinates 29,59.
  // The light with ID 3 goes at coordinates 56,35.

  int offset_x = 47 - (-nodes[1].x);
  int offset_y = 30 - nodes[1].y;

  int matrix[3][3] = {{-1, 0, offset_x}, {0, 1, offset_y}, {0, 0, 1}};

  transform_coordinates(&nodes[2026], matrix);

  printf("Coordinates: (%d,%d)\n", nodes[2026].x, nodes[2026].y);

  for (int i = 0; i < SIZE; i++)
    free(lines[i]);
}

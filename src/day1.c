#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100000

typedef struct {
  int key;
  int value;
} KeyValue;

typedef struct {
  int size;
  KeyValue map[MAX_SIZE];
} Map;

int get(Map *map, int key) {
  for (int i = 0; i < map->size; i++) {
    if (map->map[i].key == key) {
      return map->map[i].value;
    }
  }
  return 0;
}

void put(Map *map, int key, int value) {
  if (get(map, key) == 0) {
    map->map[map->size].key = key;
    map->map[map->size].value = value;
    map->size = map->size + 1;
  } else {
    for (int i = 0; i < map->size; i++) {
      if (map->map[i].key == key) {
        map->map[i].value = value;
      }
    }
  }
}

int solve(Map *map) {
  int answer = 1;
  for (int i = 0; i < 3; i++) {
    int high = 0;
    int key = -1;
    for (int j = 0; j < map->size; j++) {
      if (map->map[j].value > high) {
        high = map->map[j].value;
        key = map->map[j].key;
      }
    }
    answer *= key;
    put(map, key, -1);
  }
  return answer;
}

int solve2(Map *map) {
  int answer = 1;
  for (int i = 0; i < 3; i++) {
    int low = INT_MAX;
    int key = -1;
    for (int j = 0; j < map->size; j++) {
      if (map->map[j].value < low) {
        low = map->map[j].value;
        key = map->map[j].key;
      }
    }
    answer *= key;
    put(map, key, INT_MAX);
  }
  return answer;
}

int main() {
  printf("day1\n");

  Map map = {.size = 0};

  FILE *file = fopen("input/day1.txt", "r");
  if (file == NULL) {
    perror("Error opening file");
    return 1;
  }

  char buffer[256];
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    int key = atoi(buffer);
    put(&map, key, get(&map, key) + 1);
  }

  int answer = solve2(&map);
  printf("answer: %d\n", answer);

  fclose(file);
  return 0;
}

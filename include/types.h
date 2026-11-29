#ifndef TYPES_H
#define TYPES_H

typedef struct Island {
  float x;
  float y;
  float r;
  float terrain_cost;
} Island;

typedef struct Bridge {
  Island* orig;
  Island* dest;
  float length;
} Bridge;

typedef struct Data {
  Island* islands;
  Bridge* bridges;
  int i, b;
} Data;

#endif
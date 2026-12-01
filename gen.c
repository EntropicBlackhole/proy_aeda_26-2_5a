#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
  int n = (argc > 1) ? atoi(argv[1]) : 250;
  srand(42 + n);
  printf("i:\n");
  for (int i = 0; i < n; i++) {
    float x = ((float)rand() / RAND_MAX) * 700.0f - 350.0f;
    float y = ((float)rand() / RAND_MAX) * 480.0f - 225.0f;
    int r = 8 + rand() % 14;
    float t = 1.0f + ((y + 225.0f) / 480.0f) * 1.8f;
    printf("  %.1f %.1f %d %.1f\n", x, y, r, t);
  }
  return 0;
}
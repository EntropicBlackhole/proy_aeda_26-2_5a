#include <math.h>

#include "../include/types.h"
#include "raylib.h"
// #include <stdio.h>

#define RENDER_W 800
#define RENDER_H 600

#define SEGMENTS 64

void drawArchipelago(Data* data) {
  InitWindow(RENDER_W, RENDER_H, "lol");
  SetTargetFPS(60);
  int factor = 1;

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(SKYBLUE);
    for (int i = 0; i < data->i; i++) {
      float x = data->islands[i].x * factor + RENDER_W / 2.0f;
      float y = data->islands[i].y * factor + RENDER_H / 2.0f;
      float r = data->islands[i].r * factor;

      Vector2 p[SEGMENTS + 2];
      p[0] = (Vector2){x, y};  // centro
      float s = (float)i * 1.73f;

      for (int j = 0; j <= SEGMENTS; j++) {
        float a = -1 * ((float)j / (float)SEGMENTS) * 2.0f * PI;
        float w = sinf(2.0f * a + s) * 0.12f +
                  cosf(3.0f * a - s * 2.0f) * 0.08f +
                  sinf(5.0f * a + s * 3.0f) * 0.04f;
        float rr = r * (1.0f + w);
        // printf("%f\n", rr);
        p[j + 1] = (Vector2){x + rr * cosf(a), y + rr * sinf(a)};
      }

      DrawTriangleFan(p, SEGMENTS + 2, BROWN);
    }
    for (int i = 0; i < data->b; i++) {
      // printf("%f\n", data->bridges[i].orig->x);
      // printf("%f\n", data->bridges[i].orig->y);
      // printf("%f\n", data->bridges[i].dest->x);
      // printf("%f\n", data->bridges[i].dest->y);
      DrawLine(data->bridges[i].orig->x + RENDER_W/2, data->bridges[i].orig->y + RENDER_H/2,
               data->bridges[i].dest->x + RENDER_W/2, data->bridges[i].dest->y + RENDER_H/2, WHITE);
    }
    EndDrawing();
  }   

  CloseWindow();
}

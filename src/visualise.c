#include "raylib.h"
#include "../include/types.h"

#define RENDER_W 800
#define RENDER_H 600

void drawArchipelago(Data* data) {
  InitWindow(RENDER_W, RENDER_H, "lol");
  SetTargetFPS(60);
  int factor = 1;

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(SKYBLUE);
    for (int i = 0; i < data->i; i++) {
      DrawCircle(data->islands[i].x*factor + RENDER_W / 2,
                 data->islands[i].y*factor + RENDER_H / 2, data->islands[i].r*factor, BROWN);
    }
    EndDrawing();
  }
  CloseWindow();
}

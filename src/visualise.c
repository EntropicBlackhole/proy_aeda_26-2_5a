#include <math.h>

#include "../include/types.h"
#include "../include/analysis.h"

#include "raylib.h"
// #include <stdio.h>

#define RENDER_W 800
#define RENDER_H 600

#define SEGMENTS 64


void drawArchipelago(Data* data) {
  HistoryNode root;
  root.before = NULL;
  root.after = NULL;
  root.status = -1;
  if (data->i <= 1) return;

  InitWindow(RENDER_W, RENDER_H, "lol");
  SetTargetFPS(60);

  int algorithm = 0;  // 0 = kruskal, 1 = prim
  int playing = 1;
  float timer = 0.0f;
  float delay = 0.35f;

  kruskal(data, &root);
  HistoryNode* cur = &root;

  while (!WindowShouldClose()) {
    // keyboard
    if (IsKeyPressed(KEY_SPACE)) {
      if (!playing && cur->after == NULL) cur = &root;
      playing = !playing;
      timer = 0.0f;
    }
    if (IsKeyPressed(KEY_RIGHT)) {
      playing = 0;
      if (cur->after != NULL) cur = cur->after;
    }
    if (IsKeyPressed(KEY_LEFT)) {
      playing = 0;
      if (cur->before != NULL) cur = cur->before;
    }
    if (IsKeyPressed(KEY_R)) {
      playing = 0;
      cur = &root;
      timer = 0.0f;
    }
    if (IsKeyPressed(KEY_UP) && delay > 0.05f) delay -= 0.05f;
    if (IsKeyPressed(KEY_DOWN) && delay < 1.50f) delay += 0.05f;

    if (playing) {
      if (cur->after != NULL) {
        timer += GetFrameTime();
        if (timer >= delay) {
          timer = 0.0f;
          cur = cur->after;
        }
      } else {
        playing = 0;
      }
    }
    BeginDrawing();
    ClearBackground(SKYBLUE);

    for (int i = 0; i < data->b; i++) {
      if (data->bridges[i].banned) continue;
      DrawLineEx((Vector2){data->bridges[i].orig->x + RENDER_W / 2.0f,
                           data->bridges[i].orig->y + RENDER_H / 2.0f},
                 (Vector2){data->bridges[i].dest->x + RENDER_W / 2.0f,
                           data->bridges[i].dest->y + RENDER_H / 2.0f},
                 2.0f, Fade(WHITE, 0.25f));
    }

    float total_len = 0.0f;

    if (cur != &root) {
      HistoryNode* it = root.after;
      while (it != NULL) {
        if (it->status == 1) {
          DrawLineEx((Vector2){it->current.orig->x + RENDER_W / 2.0f,
                               it->current.orig->y + RENDER_H / 2.0f},
                     (Vector2){it->current.dest->x + RENDER_W / 2.0f,
                               it->current.dest->y + RENDER_H / 2.0f},
                     8.0f, DARKBROWN);
          total_len += it->current.length;
        }
        if (it == cur) break;
        it = it->after;
      }
    }

    // highlight status of bridge

    if (cur != &root) {
      Vector2 a = {cur->current.orig->x + RENDER_W / 2.0f,
                   cur->current.orig->y + RENDER_H / 2.0f};
      Vector2 b = {cur->current.dest->x + RENDER_W / 2.0f,
                   cur->current.dest->y + RENDER_H / 2.0f};
      if (cur->status == 3)
        DrawLineEx(a, b, 8.0f, GOLD);
      else if (cur->status == 0)
        DrawLineEx(a, b, 8.0f, RED);
      else if (cur->status == 4)
        DrawLineEx(a, b, 4.0f, BLUE);
      else if (cur->status == 1)
        DrawLineEx(a, b, 9.0f, GREEN);
    }

    // draw history
    // for (int i = 0; i < data->b; i++) {
    //   DrawLineEx((Vector2){.x = data->bridges[i].orig->x + RENDER_W / 2,
    //                        .y = data->bridges[i].orig->y + RENDER_H / 2},
    //              (Vector2){.x = data->bridges[i].dest->x + RENDER_W / 2,
    //                        .y = data->bridges[i].dest->y + RENDER_H / 2},
    //              8.0f, DARKBROWN);
    // }

      // draw islands
      for (int i = 0; i < data->i; i++) {
        float x = data->islands[i].x + RENDER_W / 2.0f;
        float y = data->islands[i].y + RENDER_H / 2.0f;
        float r = data->islands[i].r;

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

      const char* st = "ready";
      Color st_col = BLACK;
      if (algorithm == 1 && root.after == NULL) {
        st = "prim";
        st_col = ORANGE;
      } else if (cur != &root) {
        if (cur->status == 3) {
          st = "revisando";
          st_col = GOLD;
        } else if (cur->status == 4) {
          st = "buscando raiz";
          st_col = BLUE;
        } else if (cur->status == 0) {
          st = "no aceptado";
          st_col = RED;
        } else if (cur->status == 1) {
          st = "aceptado";
          st_col = GREEN;
        }
        if (cur->after == NULL) st = "Done";
      }

      DrawText(st, 338, 14, 16, st_col);
      DrawText(TextFormat("MST: %.1f", total_len), 560, 14, 16, WHITE);
      DrawText(TextFormat("%.2fs", delay), 720, 14, 16, LIGHTGRAY);

      EndDrawing();
    }

  CloseWindow();
}

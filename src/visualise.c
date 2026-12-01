#include <math.h>
#include <string.h>

#include "../include/types.h"
#include "../include/analysis.h"

#include "raylib.h"
// #include <stdio.h>

#define RENDER_W 800
#define RENDER_H 600

#define SEGMENTS 64
#define POOL_SEGS 24


static float hashf(int a, int b) { // gracias rosetta code
  unsigned int h = (unsigned int)(a * 374761393u + b * 668265263u);
  h = (h ^ (h >> 13)) * 1274126177u;
  h = h ^ (h >> 16);
  return (float)(h & 0x00ffffffu) / (float)0x01000000u;
}

static void makeBlob(Vector2* p, float x, float y, float r, float s, float amp,
                     int segs) {
  p[0] = (Vector2){x, y};
  for (int j = 0; j <= segs; j++) {
    float a = -1 * ((float)j / (float)segs) * 2.0f * PI;
    float w = sinf(2.0f * a + s) * 0.12f + cosf(3.0f * a - s * 2.0f) * 0.08f +
              sinf(5.0f * a + s * 3.0f) * 0.04f;
    float rr = r * (1.0f + amp * w);
    p[j + 1] = (Vector2){x + rr * cosf(a), y + rr * sinf(a)};
  }
}

void drawIsland(Island* island, int idx) {
  float x = island->x + RENDER_W / 2.0f;
  float y = island->y + RENDER_H / 2.0f;
  float r = island->r;
  float s = (float)idx * 1.73f;

  int n_trees = (int)(hashf(idx, 4) * 5.0f);
  int has_mountain = hashf(idx, 2) > 0.45f;
  float beach_direction = hashf(idx, 1) * 2.0f * PI;
  int has_water = hashf(idx, 3) > 0.40f;

  float lat = island->y + (hashf(idx, 5) - 0.5f) * 40.0f;
  int biome;
  // 0: tundra, 1: plains, 2: desert, 3: volcanic
  if (lat < -110.0f) biome = 0;
  else if (lat < 20.0f) biome = 1;
  else if (lat < 130.0f) biome = 2;
  else biome = 3;

  Color col_sand, col_grass, col_hill, col_rock, col_peak;
  Color col_pool, col_tree1, col_tree2;

  if (biome == 0) {
    col_sand = (Color){205, 222, 228, 255};
    col_grass = (Color){172, 214, 198, 255};
    col_hill = (Color){142, 185, 175, 255};
    col_rock = (Color){125, 136, 148, 255};
    col_peak = (Color){242, 248, 255, 255};
    col_pool = (Color){145, 220, 250, 255};
    col_tree1 = (Color){34, 92, 70, 255};
    col_tree2 = (Color){54, 125, 92, 255};
  } else if (biome == 1) {
    col_sand = (Color){222, 214, 138, 255};
    col_grass = (Color){98, 200, 74, 255};
    col_hill = (Color){76, 165, 62, 255};
    col_rock = (Color){125, 128, 132, 255};
    col_peak = (Color){178, 182, 188, 255};
    col_pool = (hashf(idx, 6) > 0.5f) ? (Color){65, 155, 235, 255}
                                      : (Color){235, 105, 35, 255};
    col_tree1 = (Color){46, 138, 52, 255};
    col_tree2 = (Color){74, 170, 62, 255};
  } else if (biome == 2) {
    col_sand = (Color){240, 222, 156, 255};
    col_grass = (Color){226, 194, 108, 255};
    col_hill = (Color){202, 166, 86, 255};
    col_rock = (Color){166, 132, 94, 255};
    col_peak = (Color){196, 164, 124, 255};
    col_pool = (Color){62, 175, 228, 255};
    col_tree1 = (Color){56, 152, 62, 255};
    col_tree2 = (Color){88, 182, 74, 255};
    if (n_trees > 2) n_trees = 2;
  } else {
    col_sand = (Color){80, 78, 86, 255};
    col_grass = (Color){106, 98, 104, 255};
    col_hill = (Color){84, 78, 84, 255};
    col_rock = (Color){66, 62, 68, 255};
    col_peak = (Color){238, 102, 32, 255};
    col_pool = (Color){242, 104, 28, 255};
    col_tree1 = (Color){64, 72, 54, 255};
    col_tree2 = (Color){84, 92, 66, 255};
    has_water = 1;
    if (n_trees > 1) n_trees = 1;
  }

  Vector2 p[SEGMENTS + 2];
  p[0] = (Vector2){x, y};  // centro

  makeBlob(p, x, y, r * 1.20f, s, 0.85f, SEGMENTS);
  DrawTriangleFan(p, SEGMENTS + 2, Fade(DARKBLUE, 0.20f));
  makeBlob(p, x, y, r * 1.10f, s, 0.92f, SEGMENTS);
  DrawTriangleFan(p, SEGMENTS + 2, Fade(DARKBLUE, 0.16f));

  makeBlob(p, x, y, r, s, 1.0f, SEGMENTS);
  DrawTriangleFan(p, SEGMENTS + 2, col_sand);

  for (int j = 0; j <= SEGMENTS; j++) {
    float a = -1 * ((float)j / (float)SEGMENTS) * 2.0f * PI;
    float w = sinf(2.0f * a + s) * 0.12f + cosf(3.0f * a - s * 2.0f) * 0.08f +
              sinf(5.0f * a + s * 3.0f) * 0.04f;
    float rr = r * (1.0f + w);
    float c = cosf(a - beach_direction);
    if (c > 0.0f) rr *= (1.0f - 0.22f * c);
    // printf("%f\n", rr);
    p[j + 1] = (Vector2){x + rr * cosf(a), y + rr * sinf(a)};
  }

  DrawTriangleFan(p, SEGMENTS + 2, col_grass);

  if (has_mountain) {
    float mx = x - cosf(beach_direction) * r * 0.18f;
    float my = y - sinf(beach_direction) * r * 0.18f;
    Vector2 mp[POOL_SEGS + 2];

    makeBlob(mp, mx, my, r * 0.42f, s + 1.1f, 0.65f, POOL_SEGS);
    DrawTriangleFan(mp, POOL_SEGS + 2, col_hill);

    makeBlob(mp, mx, my, r * 0.27f, s + 2.3f, 0.60f, POOL_SEGS);
    DrawTriangleFan(mp, POOL_SEGS + 2, col_rock);

    makeBlob(mp, mx - r * 0.04f, my - r * 0.04f, r * 0.13f, s + 3.7f, 0.50f,
             POOL_SEGS);
    DrawTriangleFan(mp, POOL_SEGS + 2, col_peak);
  }


  float px = 0.0f, py = 0.0f, pr = 0.0f;
  if (has_water) {
    float pa = beach_direction + (hashf(idx, 7) > 0.5f ? 1.65f : -1.65f);
    px = x + cosf(pa) * r * 0.30f;
    py = y + sinf(pa) * r * 0.30f;
    pr = r * (0.14f + 0.05f * hashf(idx, 8));

    Vector2 pp[POOL_SEGS + 2];
    makeBlob(pp, px, py, pr * 1.38f, s + 4.2f, 0.70f, POOL_SEGS);
    DrawTriangleFan(pp, POOL_SEGS + 2, (Color){122, 124, 128, 255});

    makeBlob(pp, px, py, pr, s + 5.1f, 0.70f, POOL_SEGS);
    DrawTriangleFan(pp, POOL_SEGS + 2, col_pool);
  }

  for (int t = 0; t < n_trees; t++) {
    float ta = beach_direction + PI * (0.45f + 1.10f * hashf(idx, 20 + t));
    float td = r * (0.18f + 0.30f * hashf(idx, 40 + t));
    float tx = x + cosf(ta) * td * 2;
    float ty = y + sinf(ta) * td * 2;
    float tr = r * (0.09f + 0.05f * hashf(idx, 60 + t));

    if (has_water) {
      float dx = tx - px;
      float dy = ty - py;
      if (dx * dx + dy * dy < (pr * 1.45f + tr) * (pr * 1.45f + tr)) continue;
    }

    DrawCircleV((Vector2){tx + 2.0f, ty + 2.0f}, tr, Fade(BLACK, 0.20f));
    DrawCircleV((Vector2){tx, ty}, tr, col_tree1);
    DrawCircleV((Vector2){tx - tr * 0.2f, ty - tr * 0.2f}, tr * 0.65f,
                col_tree2);
  }
}
void drawArchipelago(Data* data) {
  HistoryNode root;
  root.before = NULL;
  root.after = NULL;
  root.status = -1;
  root.comparisons = 0;
  if (data->i <= 1) return;

  InitWindow(RENDER_W, RENDER_H, "lol");
  SetTargetFPS(60);

  int algorithm = 1;  // 0 = kruskal, 1 = prim
  int playing = 0;
  float timer = 0.0f;
  float delay = 0.00f;
  int draw_web = 1;
  int animateAll = 1;

  double time_taken = prim(data, &root, animateAll);
  HistoryNode* cur = &root;

  while (!WindowShouldClose()) {
    // keyboard
    if (IsKeyPressed(KEY_D)) {
      animateAll = !animateAll;
      if (algorithm)
        time_taken = prim(data, cur, animateAll);
      else
        time_taken = kruskal(data, cur, animateAll);
      cur = cur;
    }
    if (IsKeyPressed(KEY_W)) {
      draw_web = !draw_web;
    }
    if (IsKeyPressed(KEY_TAB)) {
      playing = 0;
      algorithm = !algorithm;
      root.before = NULL;
      root.after = NULL;
      root.status = -1;
      if (algorithm) time_taken = prim(data, &root, animateAll);
      else
        time_taken = kruskal(data, &root, animateAll);
      cur = &root;
      timer = 0.0f;
    }
    if (IsKeyPressed(KEY_SPACE)) {
      if (!playing && cur->after == NULL) cur = &root;
      playing = !playing;
      timer = 0.0f;
    }
    if (IsKeyDown(KEY_RIGHT)) {
      playing = 0;
      if (cur->after != NULL) cur = cur->after;
    }
    if (IsKeyDown(KEY_LEFT)) {
      playing = 0;
      if (cur->before != NULL) cur = cur->before;
    }
    if (IsKeyPressed(KEY_PERIOD)) {
      playing = 0;
      if (cur->after != NULL) cur = cur->after;
    }
    if (IsKeyPressed(KEY_COMMA)) {
      playing = 0;
      if (cur->before != NULL) cur = cur->before;
    }
    if (IsKeyPressed(KEY_R)) {
      playing = 0;
      cur = &root;
      timer = 0.0f;
    }
    if (IsKeyDown(KEY_UP) && delay > 1e-2) delay -= 0.05f;
    if (IsKeyDown(KEY_DOWN) && delay < 1.50f - 1e-2) delay += 0.05f;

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
    if (draw_web)
    for (int i = 0; i < data->b; i++) {
      if (data->bridges[i].banned) continue;
      DrawLineEx((Vector2){data->bridges[i].orig->x + RENDER_W / 2.0f,
                           data->bridges[i].orig->y + RENDER_H / 2.0f},
                 (Vector2){data->bridges[i].dest->x + RENDER_W / 2.0f,
                           data->bridges[i].dest->y + RENDER_H / 2.0f},
                 2.0f, Fade(WHITE, 0.25f));
    }

    float total_len = 0.0f;



    // highlight status of bridge

    if (cur != &root) {
      HistoryNode* it = root.after;
      while (it != NULL) {
        if (it->status == 1) {
          DrawLineEx((Vector2){it->current.orig->x + RENDER_W / 2.0f,
                               it->current.orig->y + RENDER_H / 2.0f},
                     (Vector2){it->current.dest->x + RENDER_W / 2.0f,
                               it->current.dest->y + RENDER_H / 2.0f},
                     8.0f, DARKBROWN);
          total_len += it->current.length *
                       (it->current.orig->terrain_cost +
                        it->current.dest->terrain_cost) /
                       2.0f;
        }
        if (it == cur) break;
        it = it->after;
      }
    }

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
        DrawLineEx(a, b, 9.0f, DARKGREEN);
    }

    if (cur->after == NULL) {
      if (cur->status == 1) {
        DrawLineEx((Vector2){cur->current.orig->x + RENDER_W / 2.0f,
                             cur->current.orig->y + RENDER_H / 2.0f},
                   (Vector2){cur->current.dest->x + RENDER_W / 2.0f,
                             cur->current.dest->y + RENDER_H / 2.0f},
                   8.0f, DARKBROWN);
      }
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
        drawIsland(&data->islands[i], i);
      }

      const char* st = "ready";
      Color st_col = BLACK;
      if (cur != &root) {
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
          st_col = DARKGREEN;
        }
        if (cur->after == NULL) st = "fin";
      }

      DrawText((algorithm ? "Prim's algorithm" : "Kruskal's algorithm"), 20, 14, 16, WHITE);
      if (animateAll) DrawText(TextFormat("comparaciones: %d", cur->comparisons), 20, 34, 16, WHITE);
      DrawText(st, RENDER_W / 2 - 4*(int)strlen(st), 14, 16, st_col);
      DrawText(TextFormat("Costo : %.1f", total_len), 680, 14, 16, WHITE);
      DrawText(TextFormat("Delay : %.2fs", delay), 680, 34, 16, WHITE);
      DrawText(TextFormat("Debug : %d", animateAll), 680, 54, 16, WHITE);
      DrawText(TextFormat("Tiempo: %.3lf", time_taken), 680, 74, 16, WHITE);

      EndDrawing();
    }

  CloseWindow();
}

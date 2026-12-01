### Roadmap to Build This Cleanly

#### Step 1: Separate "World State" from "Solver Output" (`types.h` & `analysis.c`)

2. **Add `banned` to `Bridge`:** Starts as `false` for every bridge. Inside `kruskal` (and later `prim`), simply skip any bridge where `edges[i].banned == true`.
3. **Record animation steps instead of just final edges:** Have `kruskal` / `prim` fill an array of steps (each step = `Bridge* edge` + `status` like `ACCEPTED` or `REJECTED`) and return `total_steps`.
   * Bonus: because `steps[]` is just a flat history array, **"step backward" and "restart" become trivial**—you only move an integer cursor `current_step` forward or back to `0`!

#### Step 2: Animation & Control System (`visualise.c`)
1. **Use a timer, not frame count:** Track a `float timer` with Raylib's `GetFrameTime()`. Only advance `current_step++` when `timer >= step_delay` (e.g., `0.25s`) and `is_playing == true`.
2. **UI State & Controls:** Keep simple state variables in `visualise.c`: `current_algo` (`KRUSKAL` / `PRIM`), `is_playing`, `current_step`.
   * Map keyboard shortcuts (`Space` = play/pause, `Right`/`Left` = step forward/back, `R` = restart, `Tab` = switch algorithm) and draw matching clickable rectangles in a small top HUD bar using `CheckCollisionPointRec(GetMousePosition(), btn_rect)`.
3. **Layered rendering:**
   * Layer 1 (optional faint lines): all non-banned `data->bridges` in subtle gray/transparent so you see the full network.
   * Layer 2 (animation): loop `0 .. current_step - 1` over `steps[]`—draw `ACCEPTED` bridges in `DARKBROWN`, and if `current_step` is testing a `REJECTED` cycle edge, briefly highlight it in `RED`!
   * Layer 3: draw the islands on top so bridge endpoints tuck neatly underneath them.

#### Step 3: Coordinate Helpers & Dragging Islands (`visualise.c`)
1. **Centralize screen/world math:** Right now `+ RENDER_W / 2.0f` is repeated everywhere. Make two tiny helpers (`worldToScreen` and `screenToWorld`) so island drawing, bridge drawing, and mouse picking always agree.
2. **Dragging:**
   * Store `int dragged_island = -1`.
   * On mouse press, loop over islands and use Raylib's **`CheckCollisionPointCircle(mouse, island_screen_pos, island_radius)`** to pick one.
   * While held down, move `islands[dragged_island].x / y` using `GetMouseDelta()`.
   * Whenever an island moves, call a helper in `analysis.c` to **recalculate `.length`** for all `data->bridges` and **re-run** the active algorithm (`kruskal` or `prim`), jumping `current_step = total_steps` while dragging so the MST updates live in real time!

#### Step 4: Hover Tooltip & Click-to-Destroy Bridges (`visualise.c`)
1. **Priority order matters:** Always check **UI buttons first**, then **islands**, and **only then bridges**. Otherwise, clicking near the edge of an island might accidentally delete a bridge instead of dragging the island.
2. **Hover detection:** Loop only over bridges currently drawn in the active MST (up to `current_step`) and use Raylib's **`CheckCollisionPointLine(mouse, p1, p2, 8.0f)`** (`8.0f` pixel tolerance).
3. **Tooltip:** For the hovered bridge, format `bridge->length` with `TextFormat("%.1f", ...)` and draw a small background box + text right beside `GetMousePosition()`.
4. **Click to destroy:** On left click over `hovered_bridge`, set `hovered_bridge->banned = true`, re-run the active algorithm, and snap `current_step = total_steps` so the fallback route appears immediately.
   * **Important edge case:** If the user destroys all bridges touching one island, the graph becomes disconnected and Kruskal/Prim will return `< n - 1` accepted bridges. Just let it draw the disconnected pieces (spanning forest) and display a `"Disconnected"` status + a `"Restore Bridges"` button (`C` key) that sets all `banned = false`.

#### Step 5: Plugging in Prim Later (`analysis.c`)
Because `visualise.c` only consumes `steps[]` and calls a solver wrapper (`solveMST(data, algo, steps)`):
* Prim starts with island `0` marked `visited`.
* Repeat `n - 1` times: scan `data->bridges` for the shortest non-banned bridge with **one `visited` end and one `unvisited` end**.
* If none exists, break (disconnected); otherwise mark the new island visited and push that `Bridge*` as an `ACCEPTED` step into `steps[]`.
* Zero changes needed in `visualise.c`—toggling Kruskal $\leftrightarrow$ Prim will work automatically with tooltips, dragging, and bridge destruction.
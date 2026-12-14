#include "raylib.h"

int main() {
  InitWindow(800, 800, "stage 01 - flying rocket");
  SetTargetFPS(60);
  // these are Falcon 9's values
  const double mass = 549054;
  const double gravity = 9.81;
  const double thrust = 7607000;

  const double rocketHeight = 70;
  const double rocketWidth = 3.7;

  const double pixelsPerMeter = 1.0;
  double height = 0;
  double velocity = 0;
  double time = 0;
  while (!WindowShouldClose()) {
    const double dt = 1.0 / 60.0;
    time += dt;
    double acceleration = thrust / mass - gravity;
    velocity += acceleration * dt;
    height += velocity * dt;

    BeginDrawing();
    ClearBackground(RAYWHITE);
    const int w = static_cast<int>(rocketWidth * pixelsPerMeter);
    const int h = static_cast<int>(rocketHeight * pixelsPerMeter);
    const int x = 400 - w / 2;
    const int y = 800 - static_cast<int>(height * pixelsPerMeter) - h;
    DrawRectangle(x, y, w, h, DARKGRAY);
    DrawText("SpaceX Falcon 9", 10, 10, 20, BLACK);
    DrawText(TextFormat("Time: %.1f s", time), 10, 35, 20, BLACK);
    DrawText(TextFormat("Altitude: %.0f m", height), 10, 60, 20, BLACK);
    DrawText(TextFormat("Speed: %.1f m/s", velocity), 10, 85, 20, BLACK);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}

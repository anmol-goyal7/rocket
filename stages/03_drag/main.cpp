#include "raylib.h"
#include <cmath>

#if defined(__EMSCRIPTEN__)
#include <emscripten/emscripten.h>

// Browser viewport in physical pixels (CSS size x devicePixelRatio), so the
// canvas backing store is 1:1 with the screen while CSS keeps it at 100vw x
// 100vh. Drawing stays in raw pixels, so a fullscreen browser looks exactly
// like native.
static void ViewportPixels(int *width, int *height) {
  const double dpr = emscripten_get_device_pixel_ratio();
  *width = static_cast<int>(EM_ASM_DOUBLE({ return window.innerWidth; }) * dpr +
                            0.5);
  *height = static_cast<int>(
      EM_ASM_DOUBLE({ return window.innerHeight; }) * dpr + 0.5);
}

// Called every frame: resize the canvas when the window or zoom/DPR changed
static void FitCanvasToViewport() {
  int width = 0;
  int height = 0;
  ViewportPixels(&width, &height);
  if (width > 0 && height > 0 &&
      (width != GetScreenWidth() || height != GetScreenHeight())) {
    SetWindowSize(width, height);
  }
}
#endif

int main() {
#if defined(__EMSCRIPTEN__)
  int startWidth = 0;
  int startHeight = 0;
  ViewportPixels(&startWidth, &startHeight);
  InitWindow(startWidth, startHeight, "stage 03 - air drag");
#else
  SetConfigFlags(FLAG_FULLSCREEN_MODE);
  InitWindow(0, 0, "stage 03 - air drag");
#endif
  SetTargetFPS(60);
  // these are Falcon 9's values
  double fuel = 395700;
  const double gravity = 9.81;
  const double burnRate = 2740;
  const double exhaustVelocity = 2776;
  const double dryMass = 153354;
  const double maxThrust = burnRate * exhaustVelocity;
  const double rocketHeight = 70;
  const double rocketWidth = 3.7;
  const double seaLevelDensity = 1.225;
  const double scaleHeight = 8500;
  const double dragCoefficient = 0.3;
  const double frontalArea = PI * rocketWidth * rocketWidth / 4;
  const double pixelsPerMeter = 1.0;
  double height = 0;
  double velocity = 0;
  double time = 0;
  while (!WindowShouldClose()) {
    double mass = dryMass + fuel;
    const double dt = 1.0 / 60.0;
    time += dt;

    double thrust = 0;
    if (fuel > 0) {
      fuel -= burnRate * dt;
      thrust = maxThrust;
    }
    const double airDensity = seaLevelDensity * std::exp(-height / scaleHeight);
    // velocity * |velocity| keeps the sign, so drag always opposes the motion
    const double drag = 0.5 * airDensity * velocity * std::abs(velocity) *
                        dragCoefficient * frontalArea;
    double acceleration = (thrust - drag) / mass - gravity;
    velocity += acceleration * dt;
    height += velocity * dt;
    if (height < 0) {
      height = 0;
      velocity = 0;
    }

#if defined(__EMSCRIPTEN__)
    FitCanvasToViewport();
#endif
    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();

    BeginDrawing();
    const int groundTop = screenHeight - 60;
    DrawRectangleGradientV(0, 0, screenWidth, groundTop,
                           Color{28, 78, 158, 255}, Color{160, 200, 235, 255});
    DrawRectangle(0, groundTop, screenWidth, screenHeight - groundTop,
                  Color{96, 110, 80, 255});
    const int padTop = groundTop - 6;
    DrawRectangle(screenWidth / 2 - 40, padTop, 80, 6, GRAY);
    const float drawScale = 4.0f * static_cast<float>(pixelsPerMeter);
    const float baseX = screenWidth / 2.0f;
    const float baseY = static_cast<float>(padTop - height * pixelsPerMeter);
    auto part = [&](float left, float right, float bottom, float top,
                    Color color) {
      DrawRectangleRec({baseX + left * drawScale, baseY - top * drawScale,
                        (right - left) * drawScale, (top - bottom) * drawScale},
                       color);
    };
    const float r = static_cast<float>(rocketWidth) / 2.0f;
    const Color white = {238, 240, 242, 255};
    const Color black = {28, 28, 30, 255};

    if (thrust > 0) {
      const float flicker =
          static_cast<float>(GetRandomValue(85, 115)) / 100.0f;
      const float flameLength = 16.0f * flicker * drawScale;
      DrawTriangle(
          {baseX, baseY + flameLength}, {baseX + r * 1.1f * drawScale, baseY},
          {baseX - r * 1.1f * drawScale, baseY}, Color{255, 140, 30, 230});
      DrawTriangle({baseX, baseY + flameLength * 0.6f},
                   {baseX + r * 0.6f * drawScale, baseY},
                   {baseX - r * 0.6f * drawScale, baseY},
                   Color{255, 235, 160, 255});
    }

    part(-r, r, 0.0f, 41.2f, white);
    part(-r, r, 0.0f, 1.5f, black);
    part(-r, -r + 0.6f, 1.5f, 10.0f, black);
    part(r - 0.6f, r, 1.5f, 10.0f, black);
    part(-r, r, 41.2f, 47.7f, black);
    part(-r - 0.9f, -r, 45.5f, 47.2f, DARKGRAY);
    part(r, r + 0.9f, 45.5f, 47.2f, DARKGRAY);
    part(-r, r, 47.7f, 56.9f, white);

    const float fr = 2.6f;
    part(-fr, fr, 56.9f, 63.0f, white);
    DrawTriangle({baseX, baseY - static_cast<float>(rocketHeight) * drawScale},
                 {baseX - fr * drawScale, baseY - 63.0f * drawScale},
                 {baseX + fr * drawScale, baseY - 63.0f * drawScale}, white);
    DrawLineEx({baseX, baseY - 69.0f * drawScale},
               {baseX, baseY - 56.9f * drawScale}, 1.0f, LIGHTGRAY);
    const int minutes = static_cast<int>(time) / 60;
    const int seconds = static_cast<int>(time) % 60;
    const double fuelShown = fuel > 0 ? fuel : 0;
    const bool engineOn = thrust > 0;
    const char *phase = "ASCENT BURN";
    if (engineOn && height < 200) {
      phase = "LIFTOFF";
    } else if (!engineOn && height == 0 && velocity == 0) {
      phase = "IMPACT";
    } else if (!engineOn && velocity > 0) {
      phase = "MECO - COASTING UP";
    } else if (!engineOn) {
      phase = "FALLING";
    }

    DrawRectangle(0, 0, 300, 200, Fade(BLACK, 0.35f));
    DrawText("SPACEX FALCON 9", 15, 12, 20, WHITE);
    DrawText(TextFormat("T+ %02d:%02d", minutes, seconds), 15, 40, 20, WHITE);
    DrawText(TextFormat("SPEED     %.0f km/h", velocity * 3.6), 15, 70, 20,
             WHITE);
    DrawText(TextFormat("ALTITUDE  %.1f km", height / 1000.0), 15, 95, 20,
             WHITE);
    DrawText(TextFormat("FUEL      %.1f t", fuelShown / 1000.0), 15, 120, 20,
             WHITE);
    DrawText(engineOn ? "ENGINES   ON" : "ENGINES   OFF", 15, 145, 20,
             engineOn ? Color{255, 170, 60, 255} : LIGHTGRAY);
    DrawText(phase, 15, 172, 18, Color{255, 220, 120, 255});
    EndDrawing();
  }

  CloseWindow();
  return 0;
}

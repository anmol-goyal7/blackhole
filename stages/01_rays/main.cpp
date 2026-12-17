#include "raylib.h"
#include <Eigen/Dense>

struct blackhole {
  double radius;
  Eigen::Vector2d pos;
};

int toScreenX(double x, double scale) {
  return static_cast<int>(x * scale + 600);
}

int toScreenY(double y, double scale) {
  return static_cast<int>(GetScreenHeight() - y * scale - 400);
}
int main() {
  const int screenWidth = 1200;
  const int screenHeight = 800;

  InitWindow(screenWidth, screenHeight, "blackhole: 01 rays");
  SetTargetFPS(60);

  const double scale = 25;
  blackhole b;
  b.radius = 2;
  b.pos << 0, 0;
  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(Color{30, 30, 30, 255});
    DrawCircle(toScreenX(b.pos(0), scale), toScreenY(b.pos(1), scale),
               static_cast<float>(b.radius * scale), BLACK);

    DrawCircle(toScreenX(5, scale), toScreenY(3, scale), static_cast<float>(5),
               RED);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}

#include "raylib.h"
#include <Eigen/Dense>
#include <cmath>
#include <vector>

struct blackhole {
  double radius;
  Eigen::Vector2d pos;
};

struct ray {
  Eigen::Vector2d pos;
  Eigen::Vector2d dir;
  double h;
  std::vector<Eigen::Vector2d> trail;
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
  std::vector<ray> rays;
  double y = -10;
  while (y <= 10) {
    ray r;
    r.pos << -24, y;
    r.dir << 1, 0;
    r.h = r.pos(0) * r.dir(1) - r.pos(1) * r.dir(0);
    rays.push_back(r);
    y += 3;
  }
  while (!WindowShouldClose()) {

    for (ray &r : rays) {
      double dist = r.pos.norm();

      if (dist >= b.radius && dist < 40) {
        r.dir += -3 * r.h * r.h * r.pos * 0.1 / std::pow(dist, 5);
        r.pos += r.dir * 0.1;
        r.trail.push_back(r.pos);
      }
    }
    BeginDrawing();

    ClearBackground(Color{30, 30, 30, 255});
    DrawCircle(toScreenX(b.pos(0), scale), toScreenY(b.pos(1), scale),
               static_cast<float>(b.radius * scale), BLACK);
    for (ray &r : rays) {
      for (size_t i = 0; i + 1 < r.trail.size(); i++) {
        DrawLine(toScreenX(r.trail[i](0), scale),
                 toScreenY(r.trail[i](1), scale),
                 toScreenX(r.trail[i + 1](0), scale),
                 toScreenY(r.trail[i + 1](1), scale), YELLOW);
      }
    }
    EndDrawing();
  }

  CloseWindow();
  return 0;
}

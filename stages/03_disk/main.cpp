#include "raylib.h"
#include <Eigen/Dense>
#include <cmath>
#include <vector>

struct blackhole {
	double radius;
	Eigen::Vector3d pos;
};

struct ray {
	Eigen::Vector3d pos;
	Eigen::Vector3d dir;
	double h;
};

int main() {
	const int screenWidth = 1280;
	const int screenHeight = 720;
	const int renderW = 1280;
	const int renderH = 720;

	InitWindow(screenWidth, screenHeight, "blackhole: 03 disk");
	SetTargetFPS(60);
	Eigen::Vector3d camPos;
	camPos << 0, 4, -30;

	blackhole b;
	b.radius = 2;
	b.pos << 0, 0, 0;

	// camera axes: forward points at the black hole, right and up span the picture
	Eigen::Vector3d worldUp(0, 1, 0);
	Eigen::Vector3d forward = (b.pos - camPos).normalized();
	Eigen::Vector3d right = worldUp.cross(forward).normalized();
	Eigen::Vector3d up = forward.cross(right);

	Image img = GenImageColor(renderW, renderH, RED);
	Texture2D tex = LoadTextureFromImage(img);

	for (int x = 0; x < renderW; x++) {
		for (int y = 0; y < renderH; y++) {
			double u = (x - renderW / 2.0) / (renderW / 2.0);
			double v = (renderH / 2.0 - y) / (renderW / 2.0);

			Eigen::Vector3d dir;
			dir = forward + u * 0.5 * right + v * 0.5 * up;
			dir = dir.normalized();
			ray r;
			r.pos = camPos;
			r.dir = dir;
			r.h = r.pos.cross(r.dir).norm();
			bool raycrossed = false;

			for (int i = 0; i < 2000; i++) {
				double dist = r.pos.norm();
				if (dist < b.radius || dist > 40) {
					break;
				}
				r.dir += -3 * r.h * r.h * r.pos * 0.1 / (dist * dist * dist * dist * dist);

				double height = r.pos.y();
				r.pos += r.dir * 0.1;
				if (height * r.pos.y() < 0) {
					double distance = std::sqrt(r.pos.x() * r.pos.x() + r.pos.z() * r.pos.z());

					if (distance > 6 && distance < 12) {
						raycrossed = true;
						break;
					}
				}
			}
			Color c;
			if (raycrossed) {
				c = ORANGE;
			} else if (r.pos.norm() < b.radius) {
				c = BLACK;
			} else {
				Eigen::Vector3d d = r.dir.normalized();
				double theta = std::atan2(d(0), d(2));
				double phi = std::asin(d(1));
				int cx = (int)std::floor(theta * 6);
				int cy = (int)std::floor(phi * 6);
				if ((cx + cy) % 2 == 0) {
					c = WHITE;
				} else {
					c = DARKGRAY;
				}
			}
			ImageDrawPixel(&img, x, y, c);
		}
	}

	ExportImage(img, "media/03_disk.png");
	UpdateTexture(tex, img.data);
	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(Color{30, 30, 30, 255});
		DrawTexturePro(tex, Rectangle{0, 0, (float)renderW, (float)renderH},
		               Rectangle{0, 0, (float)screenWidth, (float)screenHeight}, Vector2{0, 0},
		               0.0f, WHITE);
		EndDrawing();
	}

	CloseWindow();
	return 0;
}

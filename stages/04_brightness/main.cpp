#include "raylib.h"
#include <Eigen/Dense>
#include <algorithm>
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

	InitWindow(screenWidth, screenHeight, "blackhole: 04 brightness");
	SetTargetFPS(60);
	Eigen::Vector3d camPos;
	camPos << 0, 4, -30;

	blackhole b;
	b.radius = 2;
	b.pos << 0, 0, 0;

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
				Eigen::Vector3d gasDir(-r.pos.z(), 0, r.pos.x());
				gasDir = gasDir.normalized();

				double gasDist = r.pos.norm();
				double gasSpeed = 0;
				gasSpeed = (1 / (std::sqrt(gasDist - b.radius)));

				double towards = gasDir.dot(-r.dir.normalized());

				double doppler = std::sqrt(1 - gasSpeed * gasSpeed) / (1 - gasSpeed * towards);
				double brightness = doppler * doppler * doppler * doppler;

				double red = std::min(255.0, 255 * brightness);
				double green = std::min(255.0, 161 * brightness);
				c = Color{(unsigned char)red, (unsigned char)green, 0, 255};
			} else if (r.pos.norm() < b.radius) {
				c = BLACK;
			} else {
				c = BLACK;
			}
			ImageDrawPixel(&img, x, y, c);
		}
	}

	ExportImage(img, "media/04_brightness.png");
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

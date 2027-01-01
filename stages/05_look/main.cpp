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

unsigned char darken(unsigned char value) {
	double x = value / 255.0;
	return 255 * 0.5 * x * x * x;
}

int main() {
	const int screenWidth = 1280;
	const int screenHeight = 720;
	const int renderW = 640;
	const int renderH = 360;

	InitWindow(screenWidth, screenHeight, "blackhole: 05 look");
	SetTargetFPS(60);
	Eigen::Vector3d camPos;
	camPos << 52, 7, -30;

	blackhole b;
	b.radius = 2;
	b.pos << 0, 0, 0;

	Eigen::Vector3d worldUp(0, 1, 0);
	Eigen::Vector3d forward = (b.pos - camPos).normalized();
	Eigen::Vector3d levelRight = worldUp.cross(forward).normalized();
	Eigen::Vector3d levelUp = forward.cross(levelRight);

	const double tilt = 20 * PI / 180;
	Eigen::Vector3d right = std::cos(tilt) * levelRight + std::sin(tilt) * levelUp;
	Eigen::Vector3d up = std::cos(tilt) * levelUp - std::sin(tilt) * levelRight;

	Image sky = LoadImage("assets/sky.png");
	if (sky.data == nullptr) {
		TraceLog(LOG_ERROR, "no assets/sky.png - run scripts/get_sky.sh first");
		CloseWindow();
		return 1;
	}

	Image img = GenImageColor(renderW, renderH, RED);

#pragma omp parallel for schedule(dynamic)
	for (int x = 0; x < renderW; x++) {
		for (int y = 0; y < renderH; y++) {
			double u = (x - renderW / 2.0) / (renderW / 2.0);
			double v = (renderH / 2.0 - y) / (renderW / 2.0);

			Eigen::Vector3d dir;
			dir = forward + u * 0.65 * right + v * 0.65 * up;
			dir = dir.normalized();
			ray r;
			r.pos = camPos;
			r.dir = dir;
			r.h = r.pos.cross(r.dir).norm();
			bool raycrossed = false;

			for (int i = 0; i < 2000; i++) {
				double dist = r.pos.norm();
				if (dist < b.radius || dist > 70) {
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
				Eigen::Vector3d d = r.dir.normalized();
				double theta = std::atan2(d.x(), d.z());
				double phi = std::asin(d.y());

				int skyX = (theta + PI) / (2 * PI) * sky.width;
				int skyY = (PI / 2 - phi) / PI * sky.height;
				skyX = std::clamp(skyX, 0, sky.width - 1);
				skyY = std::clamp(skyY, 0, sky.height - 1);
				Color photo = GetImageColor(sky, skyX, skyY);
				c = Color{darken(photo.r), darken(photo.g), darken(photo.b), 255};
			}
			ImageDrawPixel(&img, x, y, c);
		}
	}

	ImageResize(&img, screenWidth, screenHeight);
	ExportImage(img, "media/05_look.png");
	Texture2D tex = LoadTextureFromImage(img);
	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(Color{30, 30, 30, 255});
		DrawTexturePro(tex, Rectangle{0, 0, (float)screenWidth, (float)screenHeight},
		               Rectangle{0, 0, (float)screenWidth, (float)screenHeight}, Vector2{0, 0},
		               0.0f, WHITE);
		EndDrawing();
	}

	UnloadImage(sky);
	CloseWindow();
	return 0;
}

#include "raylib.h"
#include <Eigen/Dense>
#include <algorithm>
#include <cmath>
#include <filesystem>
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
	const int renderW = 1280;
	const int renderH = 720;
	const int frames = 240;
	const double view = 0.9;
	const double camDist = 30;
	const double startAngle = 2 * PI / 180;
	const double endAngle = 70 * PI / 180;

	blackhole b;
	b.radius = 2;
	b.pos << 0, 0, 0;

	Eigen::Vector3d worldUp(0, 1, 0);

	std::filesystem::create_directories("build/frames/04_camera_rise");

	for (int f = 0; f < frames; f++) {
		double t = f / (frames - 1.0);
		t = t * t * (3 - 2 * t);
		double angle = startAngle + t * (endAngle - startAngle);

		Eigen::Vector3d camPos;
		camPos << 0, camDist * std::sin(angle), -camDist * std::cos(angle);

		Eigen::Vector3d forward = (b.pos - camPos).normalized();
		Eigen::Vector3d right = worldUp.cross(forward).normalized();
		Eigen::Vector3d up = forward.cross(right);

		Image img = GenImageColor(renderW, renderH, RED);

#pragma omp parallel for schedule(dynamic)
		for (int x = 0; x < renderW; x++) {
			for (int y = 0; y < renderH; y++) {
				double u = (x - renderW / 2.0) / (renderW / 2.0);
				double v = (renderH / 2.0 - y) / (renderW / 2.0);

				Eigen::Vector3d dir;
				dir = forward + u * view * right + v * view * up;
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

		ExportImage(img, TextFormat("build/frames/04_camera_rise/frame_%04d.png", f));

		UnloadImage(img);
	}

	return 0;
}

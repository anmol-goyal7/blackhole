#include "raylib.h"
#include <Eigen/Dense>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <string>

struct blackhole {
	double radius;
	Eigen::Vector3d pos;
};

struct ray {
	Eigen::Vector3d pos;
	Eigen::Vector3d dir;
	double h;
};

double darken(double value) {
	return std::min(1.0, 0.95 * std::pow(value / 255.0, 2.4));
}

double blend(double topLeft, double topRight, double bottomLeft, double bottomRight, double fx,
             double fy) {
	double top = topLeft * (1 - fx) + topRight * fx;
	double bottom = bottomLeft * (1 - fx) + bottomRight * fx;
	return top * (1 - fy) + bottom * fy;
}

Color skyColour(const Image &sky, const Eigen::Vector3d &dir) {
	Eigen::Vector3d d = dir.normalized();
	double theta = std::atan2(d.x(), d.z());
	double phi = std::asin(d.y());

	double skyX = (theta + PI) / (2 * PI) * sky.width - 0.5;
	double skyY = (PI / 2 - phi) / PI * sky.height - 0.5;
	int x0 = std::floor(skyX);
	int y0 = std::clamp((int)std::floor(skyY), 0, sky.height - 2);
	double fx = skyX - x0;
	double fy = std::clamp(skyY - y0, 0.0, 1.0);
	int left = (x0 + sky.width) % sky.width;
	int right = (left + 1) % sky.width;

	Color a = GetImageColor(sky, left, y0);
	Color b = GetImageColor(sky, right, y0);
	Color c = GetImageColor(sky, left, y0 + 1);
	Color e = GetImageColor(sky, right, y0 + 1);

	double red = 255 * darken(blend(a.r, b.r, c.r, e.r, fx, fy));
	double green = 255 * darken(blend(a.g, b.g, c.g, e.g, fx, fy));
	double blue = 255 * darken(blend(a.b, b.b, c.b, e.b, fx, fy));
	return Color{(unsigned char)red, (unsigned char)green, (unsigned char)blue, 255};
}

double film(double x) {
	double y = x * (2.51 * x + 0.03) / (x * (2.43 * x + 0.59) + 0.14);
	return std::pow(std::min(1.0, y), 1 / 2.2);
}

double noise(int x, int y, int z) {
	unsigned int n = x * 374761393u + y * 668265263u + z * 1103515245u;
	n = (n ^ (n >> 13)) * 1274126177u;
	n = n ^ (n >> 16);
	return n / 4294967295.0;
}

double smoothNoise(double x, double y, double z, int around) {
	int i = std::floor(x), j = std::floor(y), k = std::floor(z);
	double fx = x - i, fy = y - j, fz = z - k;
	fx = fx * fx * (3 - 2 * fx);
	fy = fy * fy * (3 - 2 * fy);
	fz = fz * fz * (3 - 2 * fz);
	int a = ((i % around) + around) % around;
	int b = (a + 1) % around;
	auto level = [&](int z0) {
		double low = noise(a, j, z0) * (1 - fx) + noise(b, j, z0) * fx;
		double high = noise(a, j + 1, z0) * (1 - fx) + noise(b, j + 1, z0) * fx;
		return low * (1 - fy) + high * fy;
	};
	return level(k) * (1 - fz) + level(k + 1) * fz;
}

const double diskInner = 6;
const double diskOuter = 28;

Eigen::Vector3d gasColour(const ray &r, const blackhole &b) {
	Eigen::Vector3d gasDir(-r.pos.z(), 0, r.pos.x());
	gasDir = gasDir.normalized();

	double gasDist = r.pos.norm();
	double gasSpeed = 0;
	gasSpeed = (1 / (std::sqrt(gasDist - b.radius)));

	double towards = gasDir.dot(-r.dir.normalized());

	double doppler = std::sqrt(1 - gasSpeed * gasSpeed) / (1 - gasSpeed * towards);

	double heat = std::min(1.15, std::pow(diskInner / gasDist, 0.6) * std::sqrt(doppler));
	double brightness = 2.3 * heat * heat * heat;

	return brightness * Eigen::Vector3d(1, 0.14 + 0.54 * heat, 0.03 + 0.46 * heat * heat);
}

double dust(const Eigen::Vector3d &p, double thickness, double time) {
	double distance = std::sqrt(p.x() * p.x() + p.z() * p.z());
	double out = std::log(distance);
	double turn = std::atan2(p.z(), p.x()) / (2 * PI) + 0.3 * out;
	turn -= 0.16 * std::pow(6 / distance, 1.5) * time;
	double up = p.y() / thickness;

	double sum = 0;
	double total = 0;
	double size = 1;
	int around = 24;
	double across = 16;
	double tall = 0.8;
	for (int k = 0; k < 6; k++) {
		sum += size * smoothNoise(turn * around, out * across, up * tall + k * 10, around);
		total += size;
		size *= 0.65;
		around *= 2;
		across *= 2;
		tall *= 1.6;
	}
	return sum / total - 0.5;
}

void addGlow(Image &img) {
	Image glow = ImageCopy(img);
	for (int x = 0; x < glow.width; x++) {
		for (int y = 0; y < glow.height; y++) {
			Color p = GetImageColor(glow, x, y);
			p.r = std::max(0, p.r - 150);
			p.g = std::max(0, p.g - 150);
			p.b = std::max(0, p.b - 150);
			ImageDrawPixel(&glow, x, y, p);
		}
	}
	ImageBlurGaussian(&glow, glow.width / 60);

	for (int x = 0; x < img.width; x++) {
		for (int y = 0; y < img.height; y++) {
			Color p = GetImageColor(img, x, y);
			Color g = GetImageColor(glow, x, y);
			p.r = std::min(255.0, p.r + 0.6 * g.r);
			p.g = std::min(255.0, p.g + 0.6 * g.g);
			p.b = std::min(255.0, p.b + 0.6 * g.b);
			ImageDrawPixel(&img, x, y, p);
		}
	}
	UnloadImage(glow);
}

int main() {
	const int videoW = 1920;
	const int videoH = 1080;
	const int renderW = 3840;
	const int renderH = 2160;
	const int frames = 300;
	const double fps = 30;
	const double view = 0.65;
	const double camDist = 60;
	const double startAngle = 6.7 * PI / 180;
	const double endAngle = 16 * PI / 180;
	const double tilt = 20 * PI / 180;

	SetTraceLogLevel(LOG_WARNING);

	blackhole b;
	b.radius = 2;
	b.pos << 0, 0, 0;

	Image sky = LoadImage("assets/sky.png");
	if (sky.data == nullptr) {
		TraceLog(LOG_ERROR, "no assets/sky.png - run scripts/get_sky.sh first");
		return 1;
	}

	std::filesystem::create_directories("build/frames/05_video");

	for (int f = 0; f < frames; f++) {
		std::string file = TextFormat("build/frames/05_video/frame_%04d.png", f);
		if (FileExists(file.c_str())) {
			continue;
		}

		double time = f / fps - 6;
		double t = f / (frames - 1.0);
		t = t * t * (3 - 2 * t);
		double angle = startAngle + t * (endAngle - startAngle);

		Eigen::Vector3d camPos;
		camPos << 0.866 * std::cos(angle), std::sin(angle), -0.5 * std::cos(angle);
		camPos *= camDist;

		Eigen::Vector3d worldUp(0, 1, 0);
		Eigen::Vector3d forward = (b.pos - camPos).normalized();
		Eigen::Vector3d levelRight = worldUp.cross(forward).normalized();
		Eigen::Vector3d levelUp = forward.cross(levelRight);
		Eigen::Vector3d right = std::cos(tilt) * levelRight + std::sin(tilt) * levelUp;
		Eigen::Vector3d up = std::cos(tilt) * levelUp - std::sin(tilt) * levelRight;

		Image img = GenImageColor(renderW, renderH, BLACK);

#pragma omp parallel for schedule(dynamic)
		for (int x = 0; x < renderW; x++) {
			for (int y = 0; y < renderH; y++) {
				double u = (x - renderW / 2.0) / (renderW / 2.0);
				double v = (renderH / 2.0 - y) / (renderW / 2.0);

				ray r;
				r.pos = camPos;
				r.dir = (forward + u * view * right + v * view * up).normalized();
				r.h = r.pos.cross(r.dir).norm();
				Eigen::Vector3d light(0, 0, 0);
				double clear = 1;

				for (int i = 0; i < 20000; i++) {
					double dist = r.pos.norm();
					if (dist < b.radius || dist > 70) {
						break;
					}

					double flatDist = std::sqrt(r.pos.x() * r.pos.x() + r.pos.z() * r.pos.z());
					double gap =
					    std::max(std::abs(r.pos.y()) - 0.075 * flatDist, flatDist - diskOuter);
					double step = std::clamp(0.5 * gap, 0.05, 0.03 * dist);
					if (dist < 10) {
						step = std::min(0.05, 0.01 * dist);
					}

					r.dir += -3 * r.h * r.h * r.pos * step / (dist * dist * dist * dist * dist);
					r.pos += r.dir * step;

					double gasDist = std::sqrt(r.pos.x() * r.pos.x() + r.pos.z() * r.pos.z());
					double height = std::abs(r.pos.y());
					double thickness = 0.025 * gasDist;

					if (gasDist > diskInner && gasDist < diskOuter && height < 3 * thickness) {
						double density = std::exp(-(height * height) / (2 * thickness * thickness));
						double fade = (diskOuter - gasDist) / (diskOuter - diskInner);
						density *= fade * fade * fade;

						double n = dust(r.pos, thickness, time);
						density *= std::exp(11 * n);

						double blocked = 1 - std::exp(-(density * 0.5 * step / thickness));
						light += clear * blocked * gasColour(r, b) * std::exp(4 * n);
						clear *= 1 - blocked;
					}
				}

				Color c = BLACK;
				if (r.pos.norm() >= b.radius) {
					c = skyColour(sky, r.dir);
				}
				c.r = std::min(255.0, clear * c.r + 255 * film(light.x()));
				c.g = std::min(255.0, clear * c.g + 255 * film(light.y()));
				c.b = std::min(255.0, clear * c.b + 255 * film(light.z()));
				ImageDrawPixel(&img, x, y, c);
			}
		}

		ImageResize(&img, videoW, videoH);
		addGlow(img);
		ExportImage(img, "build/frames/05_video/part.png");
		std::filesystem::rename("build/frames/05_video/part.png", file);
		UnloadImage(img);

		std::printf("frame %d of %d\n", f + 1, frames);
		std::fflush(stdout);
	}

	UnloadImage(sky);
	return 0;
}

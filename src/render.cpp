#include "optics.hpp"
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <webp/encode.h>
struct Lamp {
  V dir;
  double k, power;
};
vector<Lamp> lamps;
double environment(V L, int channel) {
  if (L.z >= cos(12 * rad) || L.z <= 0)
    return .002;
  // Large rectangular light panels, black flags, a cool fill and white pin
  // lights.
  double a = atan2(L.y, L.x) / rad;
  double v = .018 + .072 * L.z;
  if ((a > -171 && a < -118 && L.z > .5) ||
      (a > 32 && a < 109 && L.z > .38 && L.z < .91) ||
      (a > -45 && a < 9 && L.z > .72) || (a > 150 && L.z < .66))
    v += .46 + .33 * L.z;
  else if ((a > -100 && a < -72 && L.z < .89) ||
           (a > 116 && a < 141 && L.z > .72))
    v += .21;
  else if (L.z < .49)
    v += .14;
  v *= channel == 0 ? .83 : (channel == 1 ? .92 : 1.04);
  for (auto &lamp : lamps) {
    double x = lamp.k * (lamp.dir.dot(L) - 1);
    if (x > -11)
      v += lamp.power * exp(x);
  }
  return v;
}
int main(int argc, char **argv) {
  if (argc != 6)
    return 1;
  Params q;
  cin >> q.n >> q.t >> q.c >> q.p >> q.s >> q.l >> q.g;
  Gem gem(q);
  mt19937 gen(112);
  auto U = [&]() { return (gen() + .5) / 4294967296.; };
  for (int i = 0; i < 38; i++) {
    double z = .26 + .71 * U();
    lamps.push_back({polar(sqrt(1 - z * z), 2 * pi * U(), z), 365 + U() * 400,
                     4 + 10 * U()});
  }
  int N = atoi(argv[2]), ss = atoi(argv[3]), first = atoi(argv[4]),
      last = atoi(argv[5]);
  double indices[] = {indexAt(630), indexAt(550), indexAt(460)};
  for (int frame = first; frame <= last; frame++) {
    Pose pose(pi / 2, (frame - 20) * .5 * rad);
    double scale = 1.018;
    for (V x : gem.rim)
      scale = max(scale, 1.018 * max(abs(x.x), abs(x.y)));
    vector<unsigned char> data(4 * N * N), dome(4 * N * N);
#pragma omp parallel for schedule(dynamic, 8)
    for (int i = 0; i < N; i++)
      for (int j = 0; j < N; j++) {
        double rgb[3] = {}, white = 0;
        int area = 0;
        for (int u = 0; u < ss; u++)
          for (int v = 0; v < ss; v++) {
            double x = (2 * (j + (u + .5) / ss) / N - 1) * scale,
                   y = (1 - 2 * (i + (v + .5) / ss) / N) * scale;
            V o = polar(x / cos((frame - 20) * .5 * rad), pi / 2) + pose.ey * y;
            double r2 = o.dot(o);

            if (r2 > .996) {
              bool outside = false;
              for (auto [m, h] : gem.planes)
                if (m.dot(o) > h) {
                  outside = true;
                  break;
                }
              if (outside)
                continue;
            }
            ++area;
            for (int ch = 0; ch < 3; ch++) {
              trace(
                  gem, o, pose.eye, indices[ch], 48, 2e-5, [&](V d, double w) {
                    V L = pose.world(d);
                    rgb[ch] += w * environment(L, ch);
                    if (L.z > 0 && L.z < cos(12 * rad))
                      white += w * (ch == 0 ? .2126 : ch == 1 ? .7152 : .0722);
                  });
            }
          }
        if (!area)
          continue;
        int k = 4 * (i * N + j);
        for (int ch = 0; ch < 3; ch++) {
          double x = rgb[ch] / area;
          data[k + ch] = round(
              255 *
              pow(min(1., x * (2.51 * x + .03) / (x * (2.43 * x + .59) + .14)),
                  1 / 2.2));
          dome[k + ch] = round(255 * pow(white / area, 1 / 2.2));
        }
        dome[k + 3] = data[k + 3] = round(255. * area / (ss * ss));
      }
    for (int mode = 0; mode < 2; mode++) {
      uint8_t *result;
      size_t bytes =
          WebPEncodeRGBA((mode ? dome : data).data(), N, N, 4 * N, 93, &result);
      ofstream file(string(argv[1]) + (mode ? "-d" : "-s") + to_string(frame) +
                        ".webp",
                    ios::binary);
      file.write((char *)result, bytes);
      assert(file.good());
      WebPFree(result);
    }
  }
}

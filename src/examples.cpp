#include "studio.hpp"
#include <fstream>
#include <iostream>
#include <webp/encode.h>
void writeWebp(const string &path, int N, vector<unsigned char> &b) {
  uint8_t *result;
  size_t sz = WebPEncodeRGBA(b.data(), N, N, 4 * N, 96, &result);
  ofstream output(path + ".webp", ios::binary);
  output.write((char *)result, sz);
  assert(output.good());
  WebPFree(result);
}
int main(int argc, char **argv) {
  if (argc != 3)
    return 1;
  string id = argv[1];
  Params q;
  cin >> q.n >> q.t >> q.c >> q.p >> q.s >> q.l >> q.g;
  Gem gem(q);
  setupStudio();
  // Face-up false color maps weight all exits. The two studio poses use
  // common mid-girdle coordinates to align their radiance difference.
  const int N = 500;
  vector<vector<unsigned char>> data(3, vector<unsigned char>(4 * N * N));
  bool map = id == "reference" || id == "thirteen" || id == "fifteen";
  double scale = 1.018;
  for (V p : gem.rim)
    scale = max(scale, 1.018 * max(abs(p.x), abs(p.y)));
#pragma omp parallel for schedule(dynamic, 4)
  for (int y = 0; y < N; y++)
    for (int x = 0; x < N; x++) {
      int idx = 4 * (y * N + x), area = 0;
      double rgb[2][3]{}, hit[2][3]{};
      for (double dx : {.25, .75})
        for (double dy : {.25, .75}) {
          double xx = (2 * (x + dx) / N - 1) * scale,
                 yy = (1 - 2 * (y + dy) / N) * scale;
          V o = {-yy, xx, 0};
          bool ok = true;
          for (auto [v, h] : gem.planes)
            if (v.dot(o) > h) {
              ok = false;
              break;
            }
          if (!ok)
            continue;
          area++;
          for (int t = 0; t < (map ? 1 : 2); t++) {
            Pose pose(pi / 2, map ? 0 : (2 * t - 1) * rad);
            for (int ch = 0; ch < 3; ch++) {
              trace(gem, o, pose.eye, indexAt(array{630, 550, 460}[ch]), 120,
                    1e-9, [&](V d, double w) {
                      V L = pose.world(d);
                      if (map) {
                        for (int s = 0; s < 2; s++) {
                          hit[s][L.z <= 0                         ? 2
                                 : L.z >= cos((12 + 8 * s) * rad) ? 1
                                                                  : 0] +=
                              w * array{.2126, .7152, .0722}[ch];
                        }
                      } else
                        rgb[t][ch] += w * environment(L, ch);
                    });
            }
          }
        }
      if (!area)
        continue;
      if (map) {
        for (int t = 0; t < 2; t++)
          for (int ch = 0; ch < 3; ch++) {
            double v = hit[t][0] * array{233, 248, 251}[ch] +
                       hit[t][1] * array{28, 53, 102}[ch] +
                       hit[t][2] * array{255, 111, 43}[ch];
            data[t][idx + ch] = round(v / area);
          }
      } else {
        double Y[2] = {};
        for (int t = 0; t < 2; t++)
          for (int ch = 0; ch < 3; ch++) {
            double a = rgb[t][ch] / area;
            Y[t] += a * array{.2126, .7152, .0722}[ch];
            data[t][idx + ch] =
                round(255 * pow(min(1., a * (2.51 * a + .03) /
                                            (a * (2.43 * a + .59) + .14)),
                                1 / 2.2));
          }
        double m = 1 - exp(-2.2 * abs(Y[0] - Y[1]));
        for (int ch = 0; ch < 3; ch++)
          data[2][idx + ch] = round(array{19, 23, 33}[ch] +
                                    array{236, 216, 150}[ch] *
                                        pow(m, array{.65, 1.45, 3.8}[ch]));
      }
      for (auto &d : data)
        d[idx + 3] = round(255. * area / 4);
    }
  for (int i = 0; i < (map ? 2 : 3); i++)
    writeWebp(string(argv[2]) + "/" + id + "-" +
                  (map ? array{"12", "20"}[i]
                       : array{"before", "after", "change"}[i]),
              N, data[i]);
}

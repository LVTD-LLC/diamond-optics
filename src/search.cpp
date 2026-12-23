#include "optics.hpp"
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
struct Result {
  double b = 0, s2 = 0, lost = 0, res = 0, hood = 0, high = 0, wide = 0;
};
struct Paths {
  V dir[4096];
  double weight[4096];
  int num = 0;
  double diff2(double k) const {
    double sum = 0;
    for (int i = 0; i < num; i++) {
      double w = weight[i];
      sum += w * w;
      for (int j = 0; j < i; j++) {
        double cosd = dir[i].dot(dir[j]);
        if (cosd < 1 - 72 / k)
          continue;
        double h = sqrt(.5 + .5 * min(1., cosd));
        sum += 2 * w * weight[j] * exp(2 * k * (h - 1)) / h;
      }
    }
    return max(0., sum * .5);
  }
};
struct Sample {
  double radius, theta;
  Pose p[2];
  double n;
};
vector<Sample> samples(int size, int seed, double tilt, double step, bool rgb) {
  mt19937 gen(seed);
  auto U = [&]() { return (gen() + .5) / 4294967296.; };
  vector<Sample> a;
  for (int i = 0; i < size; i++) {
    double r = sqrt(U()), theta = U(), phi = 2 * pi * U(),
           t = (2 * U() - 1) * tilt * rad;
    double nm = 555;
    if (rgb) {
      double u = U();
      nm = u < .2126 ? 630 : u < .9278 ? 550 : 460;
    }
    a.push_back(
        {r,
         theta,
         {Pose(phi, t - step * .5 * rad), Pose(phi, t + step * .5 * rad)},
         indexAt(nm)});
  }
  return a;
}
Result eval(const Gem &gem, const vector<Sample> &a, int limit, double eps,
            double block, double k) {
  Result out;
  double mask = cos(block * rad);
  for (auto &sam : a) {
    Paths paths;
    V o = gem.sample(sam.radius, sam.theta);
    int sign = 1;
    for (auto &pose : sam.p) {
      out.res += trace(gem, o, pose.eye, sam.n, limit, eps, [&](V d, double w) {
        V L = pose.world(d);
        if (L.z <= 0)
          out.lost += w;
        else if (L.z >= mask)
          out.hood += w;
        else {
          out.b += w;
          if (L.z > .5)
            out.high += w;
          paths.dir[paths.num] = L;
          paths.weight[paths.num++] = w * sign;
        }
      });
      sign = -1;
    }
    out.s2 += paths.diff2(k);
    out.wide += paths.diff2(100);
  }
  double z = .5 / a.size();
  return {out.b * z,    out.s2 * 2 * z, out.lost * z,    out.res * z,
          out.hood * z, out.high * z,   out.wide * 2 * z};
}
int main(int argc, char **argv) {
  if (argc != 10)
    return 1;
  int size = atoi(argv[1]), seed = atoi(argv[2]), reps = atoi(argv[3]),
      limit = atoi(argv[4]);
  double eps = atof(argv[5]), tilt = atof(argv[6]), step = atof(argv[7]),
         block = atof(argv[8]);
  bool rgb = atoi(argv[9]);
  vector<Params> list;
  Params q;
  while (cin >> q.n >> q.t >> q.c >> q.p >> q.s >> q.l >> q.g)
    list.push_back(q);
  cout << "n,t,c,p,s,l,g,depth,min_g,seed,B,S,down,residual,blocked,B60,Swide,"
          "score\n"
       << setprecision(12);
  vector<vector<Sample>> sam;
  for (int j = 0; j < reps; j++)
    sam.push_back(samples(size, seed + j, tilt, step, rgb));
  vector<Result> results(list.size() * reps);
#pragma omp parallel for schedule(dynamic)
  for (int i = 0; i < int(results.size()); i++)
    results[i] =
        eval(Gem(list[i / reps]), sam[i % reps], limit, eps, block, 365);
  for (int i = 0; i < int(results.size()); i++) {
    auto [n, t, c, p, s, l, g] = list[i / reps];
    Gem gem(list[i / reps]);
    auto r = results[i];
    cout << n << ',' << t << ',' << c << ',' << p << ',' << s << ',' << l << ','
         << g << ',' << (gem.top - gem.base) / 2 << ',' << gem.minG << ','
         << seed + i % reps << ',' << r.b << ',' << sqrt(r.s2) << ',' << r.lost
         << ',' << r.res << ',' << r.hood << ',' << r.high << ','
         << sqrt(r.wide) << ',' << sqrt(r.b * sqrt(r.s2)) << '\n';
  }
  return 0;
}

#define main search_main
#include "search.cpp"
#undef main
// Integrate a small circular patch on the girdle plane at each pose.
// Three broadband channels combined before differencing between poses.
double integrated(const Gem &gem, const vector<Sample> &a, double radius,
                  int count) {
  double total = 0;
  for (auto &sam : a) {
    Paths paths;
    V o = gem.sample((.995 - radius) * sam.radius, sam.theta);
    int sign = 1;
    for (auto &pose : sam.p) {
      for (int j = 0; j < count; j++) {
        V point = j == 0 ? o : o + polar(radius * .7637626158, j * pi / 3);
        if (count > 7) {
          double angle = 2.399963229728653 * j;
          point = o + polar(radius * sqrt((j + .5) / count), angle);
        }
        for (auto [nm, mix] : array<pair<double, double>, 3>{
                 {{630, .2126}, {550, .7152}, {460, .0722}}}) {
          trace(gem, point, pose.eye, indexAt(nm), 80, 1e-5,
                [&](V d, double w) {
                  V L = pose.world(d);
                  if (L.z > 0 && L.z < cos(12 * rad)) {
                    assert(paths.num < 4096);
                    paths.dir[paths.num] = L;
                    paths.weight[paths.num++] = w * sign * mix / count;
                  }
                });
        }
      }
      sign = -1;
    }
    total += paths.diff2(365);
  }
  return sqrt(total / a.size());
}
int main(int argc, char **) {
  int count = argc == 1 ? 7 : 31;
  vector<Params> list;
  Params q;
  while (cin >> q.n >> q.t >> q.c >> q.p >> q.s >> q.l >> q.g)
    list.push_back(q);
  cout << "n,t,c,p,s,l,g,seed,patch_radius_fraction_diameter,S\n"
       << setprecision(12);
  vector<double> scores(list.size() * 12);
#pragma omp parallel for schedule(dynamic)
  for (int i = 0; i < int(scores.size()); i++)
    scores[i] =
        integrated(Gem(list[i / 12]),
                   samples(count == 7 ? 2048 : 1024,
                           (count == 7 ? 15211 : 16301) + i % 12, 9, 2, false),
                   .02, count);
  for (int i = 0; i < int(scores.size()); i++) {
    auto [n, t, c, p, s, l, g] = list[i / 12];
    cout << n << ',' << t << ',' << c << ',' << p << ',' << s << ',' << l << ','
         << g << ',' << (count == 7 ? 15211 : 16301) + i % 12 << ",0.01,"
         << scores[i] << '\n';
  }
}

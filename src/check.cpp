#include "optics.hpp"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
#include <string>
using Face = vector<V>;
// Clip a large square on each supporting plane against all the others.
vector<Face> mesh(const Gem &gem) {
  vector<Face> faces;
  for (auto [v, h] : gem.planes) {
    V x = v.cross(abs(v.z) < .9 ? V{0, 0, 1} : V{1, 0, 0}).unit() * 3,
      y = v.cross(x), c = v * h;
    Face f = {c + x + y, c - x + y, c - x - y, c + x - y};
    for (auto [n, r] : gem.planes) {
      if (n.dot(v) > 1 - 1e-12)
        continue;
      Face out;
      for (size_t i = 0; i < f.size(); i++) {
        V a = f[i], b = f[(i + 1) % f.size()];
        double da = n.dot(a) - r, db = n.dot(b) - r;
        if (da <= 0)
          out.push_back(a);
        if ((da < 0 && db > 0) || (da > 0 && db < 0))
          out.push_back(a + (b - a) * (da / (da - db)));
      }
      f = out;
    }
    Face clean;
    for (V p : f)
      if (clean.empty() || (p - clean.back()).dot(p - clean.back()) > 1e-16)
        clean.push_back(p);
    if (clean.size() >= 2 &&
        (clean[0] - clean.back()).dot(clean[0] - clean.back()) < 1e-16)
      clean.pop_back();
    assert(clean.size() >= 3);
    faces.push_back(clean);
  }
  return faces;
}
void exportMesh(const vector<Face> &faces) {
  vector<V> verts;
  map<pair<int, int>, int> edges;
  double vol = 0;
  cout << setprecision(12) << "# Units mm, 6.50 mm nominal short span\n";
  for (auto &face : faces) {
    vector<int> idx;
    for (V p : face) {
      int i = 0;
      while (i < (int)verts.size() && (verts[i] - p).dot(verts[i] - p) > 1e-16)
        i++;
      if (i == (int)verts.size()) {
        verts.push_back(p);
        cout << "v " << p.x * 3.25 << " " << p.y * 3.25 << " " << p.z * 3.25
             << "\n";
      }
      idx.push_back(i + 1);
    }
    for (size_t i = 1; i + 1 < face.size(); i++)
      vol += face[0].dot(face[i].cross(face[i + 1])) / 6;
    cout << "f";
    for (size_t i = 0; i < idx.size(); i++) {
      cout << " " << idx[i];
      edges[{idx[i], idx[(i + 1) % idx.size()]}]++;
    }
    cout << "\n";
  }
  for (auto [e, count] : edges)
    assert(count == 1 && edges.at({e.second, e.first}) == 1);
  assert(verts.size() + faces.size() == edges.size() / 2 + 2);
  cerr << "Closed mesh, vertices " << verts.size() << ", faces " << faces.size()
       << ", volume mm^3 " << vol * pow(3.25, 3) << "\n";
}
void test(const Gem &gem, const vector<Face> &faces) {
  double n = indexAt(589.3);
  assert(abs(n - 2.4175) < .001);
  assert(abs(fresnel(1, 1, n) - pow((n - 1) / (n + 1), 2)) < 1e-12);
  assert(abs(asin(1 / n) / rad - 24.44) < .02);
  mt19937 gen(731);
  auto u = [&]() { return (gen() + .5) / 4294967296.; };
  double err = 0, norm = 0, energy = 0, recip = 0;
  for (int k = 0; k < 20000; k++) {
    V o = gem.sample(.98 * sqrt(u()), u()),
      d = V{u() - .5, u() - .5, u() - .5}.unit(), p = o;
    int facet = gem.hit(p, d);
    double dist = 10;
    int best = -1;
    // Independent Moller-Trumbore triangle intersection.
    for (int i = 0; i < int(faces.size()); i++) {
      auto &f = faces[i];
      for (int j = 1; j + 1 < int(f.size()); j++) {
        V a = f[j] - f[0], b = f[j + 1] - f[0], h = d.cross(b), s = o - f[0],
          q = s.cross(a);
        double det = a.dot(h);
        if (abs(det) < 1e-14)
          continue;
        double x = s.dot(h) / det, y = d.dot(q) / det, t = b.dot(q) / det;
        if (t > 0 && x >= 0 && y >= 0 && x + y <= 1 && t < dist) {
          dist = t;
          best = i;
        }
      }
    }
    assert(facet == best);
    err = max(err, abs(dist - (p - o).dot(d)));
    double total = 0;
    double tail = trace(gem, o, Pose(u() * 2 * pi, u() * .3).eye, n, 100, 1e-9,
                        [&](V L, double w) {
                          assert(w >= 0 && w <= 1);
                          total += w;
                          norm = max(norm, abs(1 - L.dot(L)));
                        });
    energy = max(energy, abs(total + tail - 1));
    double ci = u(), ct = sqrt(1 - (1 - ci * ci) / (n * n));
    recip = max(recip, abs(fresnel(ci, ct, 1 / n) - fresnel(ct, ci, n)));
  }
  cerr << "20000 trials. Max error in distance " << err << ", squared norm "
       << norm << ", energy " << energy << ", reciprocity " << recip << "\n";
  assert(err < 1e-10 && norm < 1e-9 && energy < 1e-12 && recip < 1e-12);
}
int main(int argc, char **) {
  Params q;
  while (cin >> q.n >> q.t >> q.c >> q.p >> q.s >> q.l >> q.g) {
    Gem gem(q);
    auto faces = mesh(gem);
    exportMesh(faces);
    if (argc == 1)
      test(gem, faces);
  }
}

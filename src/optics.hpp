#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <immintrin.h>
#include <string>
#include <vector>
using namespace std;
constexpr double pi = M_PI, rad = pi / 180;
struct V {
  double x, y, z;
  V operator+(V v) const { return {x + v.x, y + v.y, z + v.z}; }
  V operator-(V v) const { return {x - v.x, y - v.y, z - v.z}; }
  V operator*(double k) const { return {x * k, y * k, z * k}; }
  double dot(V v) const { return x * v.x + y * v.y + z * v.z; }
  V cross(V v) const {
    return {y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x};
  }
  V unit() const { return *this * (1 / sqrt(dot(*this))); }
};
V polar(double r, double a, double z = 0) {
  return {r * cos(a), r * sin(a), z};
}
struct Params {
  int n;
  double t, c, p, s, l, g = .04;
}; // girdle at the mains, fraction of diameter
struct Plane {
  V v;
  double h;
};
struct Gem {
  Params q;
  vector<Plane> planes;
  static constexpr int maxp = 256;
  alignas(32) double X[maxp], Y[maxp], Z[maxp], H[maxp];
  int count;
  double top, base, minG;
  void add(V a, V b, V c) {
    V v = (b - a).cross(c - a).unit();
    if (v.dot(a) < 0)
      v = v * (-1);
    planes.push_back({v, v.dot(a)});
  }
  vector<V> rim;
  vector<double> cdf;
  V sample(double r, double u) const {
    size_t i = lower_bound(cdf.begin(), cdf.end(), u) - cdf.begin();
    double lo = i ? cdf[i - 1] : 0, f = (u - lo) / (cdf[i] - lo);
    return (rim[i] * (1 - f) + rim[(i + 1) % rim.size()] * f) * r;
  }
  void steps(string name) {
    auto [n, t, c, p, s, l, g] = q;
    double w = name == "rectangle" ? 1.35 : 1;
    if (name == "hexagon") {
      for (int i = 0; i < 6; i++)
        rim.push_back(polar(1 / cos(pi / 6), i * pi / 3));
    } else {
      assert(name == "square" || name == "rectangle");
      double h = .32;
      rim = {{w, 1 - h, 0},   {w - h, 1, 0},   {-w + h, 1, 0}, {-w, 1 - h, 0},
             {-w, -1 + h, 0}, {-w + h, -1, 0}, {w - h, -1, 0}, {w, -1 + h, 0}};
    }
    assert(int(rim.size()) == n);
    double r = 1 - (1 - t) * s, z = g + (1 - r) * tan((c + 5) * rad);
    top = z + (r - t) * tan((c - 5) * rad);
    double b = -g - l * tan((p + 2) * rad);
    base = b - (1 - l) * tan((p - 2) * rad);
    planes.push_back({{0, 0, 1}, top});
    minG = g;
    for (int i = 0; i < n; i++) {
      V x = rim[i], y = rim[(i + 1) % n], up = {0, 0, 1};
      add(x + up * g, y + up * g, x * r + up * z);
      add(x * r + up * z, y * r + up * z, x * t + up * top);
      add(x - up * g, y - up * g, x * (1 - l) + up * b);
      add(x * (1 - l) + up * b, y * (1 - l) + up * b, up * base);
      add(x, y, x + up * g);
    }
  }
  Gem(Params params) : q(params) {
    string name = getenv("OUTLINE") ? getenv("OUTLINE") : "round";
    if (name == "round" || name == "oval") {
      brilliant();
      double w = name == "oval" ? 1.25 : 1;
      for (int i = 0; i < 8 * q.n; i++) {
        V a = polar(1, i * pi / (4 * q.n));
        a.x *= w;
        rim.push_back(a);
      }
      for (auto &plane : planes) {
        plane.v.x /= w;
        double length = sqrt(plane.v.dot(plane.v));
        plane.h /= length;
        plane.v = plane.v * (1 / length);
      }
    } else
      steps(name);
    double area = 0;
    for (size_t i = 0; i < rim.size(); i++) {
      area += rim[i].cross(rim[(i + 1) % rim.size()]).z;
      cdf.push_back(area);
      for (auto [v, h] : planes)
        assert(v.dot(rim[i]) <= h + 1e-10);
    }
    for (auto &x : cdf)
      x /= area;
    load();
  }
  void brilliant() {
    auto [n, t, c, p, s, l, g] = q;
    double a = pi / n, u = cos(a), r = t * u + s * (1 - t * u),
           tc = tan(c * rad), tp = tan(p * rad);
    top = g + (1 - t) * tc;
    base = -g - tp;
    planes.push_back({{0, 0, 1}, top});
    for (int i = 0; i < n; ++i) {
      double f = 2 * i * a;
      V m = polar(1, f, g), b = polar(1, f, -g), T = polar(t, f, top);
      V star = polar(r, f + a, g + (1 - r * u) * tc),
        joint = polar(1 - l, f + a, -g - (1 - (1 - l) * u) * tp);
      add(m, T, star);
      add(star, T, polar(t, f + 2 * a, top));
      add(b, joint, {0, 0, base});
      for (int j : {0, 2}) {
        add(star, polar(1, f + a, g), polar(1, f + j * a, g));
        add(joint, polar(1, f + a, -g), polar(1, f + j * a, -g));
      }
    }
    minG = g;
    for (int i = 0; i < 8 * n; ++i) {
      V xy = polar(1, i * a / 4);
      double high = 1, low = -1;
      for (auto [v, h] : planes) {
        double z = (h - v.dot(xy)) / v.z;
        if (v.z > 0)
          high = min(high, z);
        else
          low = max(low, z);
      }
      minG = min(minG, (high - low) * .5);
    }
    for (int i = 0; i < 8 * n; ++i)
      planes.push_back({polar(1, (i + .5) * a / 4), cos(a / 8)});
  }
  void load() {
    count = planes.size();
    assert(count <= maxp && minG > 0);
    for (int i = 0; i < (count + 3) / 4 * 4; ++i) {
      auto [v, h] = planes[i % count];
      X[i] = v.x;
      Y[i] = v.y;
      Z[i] = v.z;
      H[i] = h;
    }
  }
  // Exit from inside a convex polyhedron. Compare distance ratios without
  // division.
  int hit(V &o, V d) const {
    using D = __m256d;
    D ox = _mm256_set1_pd(o.x), oy = _mm256_set1_pd(o.y),
      oz = _mm256_set1_pd(o.z);
    D dx = _mm256_set1_pd(d.x), dy = _mm256_set1_pd(d.y),
      dz = _mm256_set1_pd(d.z);
    D A = _mm256_set1_pd(10), B = _mm256_set1_pd(1), idx = _mm256_setzero_pd();
    for (int i = 0; i < count; i += 4) {
      D x = _mm256_load_pd(X + i), y = _mm256_load_pd(Y + i),
        z = _mm256_load_pd(Z + i);
      D num = _mm256_load_pd(H + i) - (x * ox + y * oy + z * oz),
        den = x * dx + y * dy + z * dz;
      D valid = _mm256_cmp_pd(den, _mm256_set1_pd(1e-12), _CMP_GT_OQ);
      D m = _mm256_and_pd(valid, _mm256_cmp_pd(num * B, den * A, _CMP_LT_OQ));
      A = _mm256_blendv_pd(A, num, m);
      B = _mm256_blendv_pd(B, den, m);
      idx = _mm256_blendv_pd(idx, _mm256_set1_pd(i), m);
    }
    int j = 0;
    for (int k = 1; k < 4; ++k)
      if (A[k] * B[j] < A[j] * B[k])
        j = k;
    o = o + d * (A[j] / B[j]);
    return (int(idx[j]) + j) % count;
  }
};
double indexAt(double nm) {
  double x = nm * nm * 1e-6;
  return sqrt(1 + .3306 * x / (x - .175 * .175) +
              4.3356 * x / (x - .106 * .106));
}
double fresnel(double ci, double ct, double ratio) {
  double s = (ratio * ci - ct) / (ratio * ci + ct),
         p = (ci - ratio * ct) / (ci + ratio * ct);
  return .5 * (s * s + p * p);
}
// 'eye' points toward viewer. 'o' is in the z=0 girdle plane, within the rim.
template <class F>
double trace(const Gem &gem, V o, V eye, double n, int limit, double eps,
             F record) {
  V v = gem.planes[gem.hit(o, eye)].v;
  double ci = v.dot(eye), ct = sqrt(1 - (1 - ci * ci) / (n * n)),
         f = fresnel(ci, ct, 1 / n);
  record(v * (2 * ci) - eye, f);
  V d = (v * ci - eye) * (1 / n) - v * ct;
  double w = 1 - f;
  for (int k = 0; k < limit && w > eps; ++k) {
    v = gem.planes[gem.hit(o, d)].v;
    ci = v.dot(d);
    double h = 1 - n * n * (1 - ci * ci);
    if (h > 0) {
      ct = sqrt(h);
      f = fresnel(ci, ct, n);
      record(d * n + v * (ct - n * ci), w * (1 - f));
      w *= f;
    }
    d = d - v * (2 * ci);
  }
  return w;
}
struct Pose {
  V ex, ey, eye;
  Pose(double phi, double tilt) {
    V a = polar(1, phi);
    eye = a * sin(tilt) + V{0, 0, cos(tilt)};
    ey = {-a.y, a.x, 0};
    ex = ey.cross(eye);
  }
  V world(V d) const { return {d.dot(ex), d.dot(ey), d.dot(eye)}; }
};

#pragma once
#include "optics.hpp"
#include <random>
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
void setupStudio() {
  lamps.clear();
  mt19937 gen(112);
  auto U = [&]() { return (gen() + .5) / 4294967296.; };
  for (int i = 0; i < 38; i++) {
    double z = .26 + .71 * U();
    lamps.push_back({polar(sqrt(1 - z * z), 2 * pi * U(), z), 365 + U() * 400,
                     4 + 10 * U()});
  }
}

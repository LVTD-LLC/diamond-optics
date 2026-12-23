"""Replay rankings and check the analytic spot integral independently."""

import csv
import subprocess
import os
import numpy as np
from study import names, read, key

z, w = np.polynomial.legendre.leggauss(200)
phi = np.arange(360) * np.pi / 180
x = np.outer(np.sqrt(1 - z * z), np.cos(phi))
for k in [100, 365]:
    for angle in [0, 2, 6, 15, 32, 90, 180]:
        t = np.deg2rad(angle)
        d2 = np.cos(t) * z[:, None] + np.sin(t) * x
        num = np.mean(w @ np.exp(k * (z[:, None] + d2 - 2))) * 2 * k
        h = np.cos(t / 2)
        formula = np.exp(2 * k * (h - 1)) / h if np.cos(t) >= 1 - 72 / k else 0
        assert abs(num - formula) < 1e-10
print("Spot kernel passed independent numerical integration.")
for shape in names:
    f = read(shape, "rank")
    result = subprocess.run(
        ["./search", "131072", "2502", "1", "100", "1e-8", "9", "2", "12", "1"],
        input="".join(" ".join(map(str, key(r))) + "\n" for r in f),
        text=True,
        capture_output=True,
        check=True,
        env=dict(os.environ, OUTLINE=shape, OMP_NUM_THREADS=os.getenv("THREADS", "12")),
    )
    rows = list(csv.DictReader(result.stdout.splitlines()))
    assert len(rows) == len(f)
    for x, y in zip(f, rows):
        assert max(abs(x[k] - float(y[k])) for k in x) < 1e-8
    b = max(f, key=lambda r: r["B"])
    u = max(r["B"] + r["residual"] for r in f if r != b)
    print(shape, len(f), "replayed, top B", b["B"], "largest other B plus residual", u)

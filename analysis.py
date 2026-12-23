"""Generate the evidence table and check all optical and geometry outputs."""

import csv
import json
import numpy as np
from study import read, cuts, names, out, key, grid
from geometry import geometry

data = []
for name, params in cuts().items():
    if name in names:
        assert len(read(name, "grid")) == len(set(grid(name)))
        assert params == key(max(read(name, "rank"), key=lambda a: a["B"]))
    obj = geometry(name, params)
    log = (out / (name + ".obj.log")).read_text()
    assert "20000 trials" in log
    row = dict(
        id=name,
        params=params,
        facets=len(obj["f"]) - (8 * params[0] if name not in names[:3] else params[0]),
    )
    for mode in [
        "validation",
        "axial",
        "tilted",
        "small",
        "shadow",
        "fine",
        "patch",
        "dense",
    ]:
        samples = read(name, mode)
        assert len(samples) == (
            20 if mode == "validation" else 12 if mode in ("patch", "dense") else 8
        )
        assert all(key(r) == params for r in samples)
        avg = {
            k: float(np.mean([r[k] for r in samples]))
            for k in [
                "S",
                "B",
                "blocked",
                "down",
                "residual",
                "Swide",
                "B60",
                "depth",
                "min_g",
                "score",
            ]
            if k in samples[0]
        }
        for k in ["S", "B"]:
            if k not in avg:
                continue
            base = read("reference", mode)
            delta = np.array([r[k] - b[k] for r, b in zip(samples, base, strict=True)])
            avg[k + "margin"] = float(
                delta.std(ddof=1)
                * {8: 2.365, 12: 2.201, 20: 2.093}[len(delta)]
                / np.sqrt(len(delta))
            )
        row[mode] = avg
    if name in names or name == "thirteen":
        vals = [r["B"] for r in read(name, "tolerance")]
        assert len(vals) == 27
        row["range"] = [min(vals), max(vals)]
    data.append(row)
    print(
        name,
        params,
        *(
            f"{k}={row['validation'][k]:.6f}"
            for k in ["B", "S", "Bmargin", "down", "blocked", "residual", "depth"]
        ),
        *(
            f"{k}={row[k]['S' if k in ['patch', 'dense'] else 'B']:.5f}"
            for k in ["axial", "tilted", "shadow", "small", "patch", "dense"]
            if k in row
        ),
        row.get("range", "n/a"),
    )
for path in out.glob("*.csv"):
    for r in csv.DictReader(path.open()):
        if "B" not in r:
            continue
        assert (
            abs(1 - sum(float(r[k]) for k in ["B", "blocked", "down", "residual"]))
            < 5e-10
        )
        assert abs(float(r["score"]) ** 2 - float(r["B"]) * float(r["S"])) < 5e-10
        assert float(r["min_g"]) > 0.01
if data:
    (out / "summary.json").write_text(json.dumps(data, indent=2))
    print("All energy, parameter, score and plane checks passed")

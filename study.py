"""Reproduce the expanded diamond study. Run after make from this directory."""

import csv
import subprocess
import sys
import os
from pathlib import Path
from itertools import product

names = ["hexagon", "square", "rectangle", "oval"]
controls = {
    "reference": (8, 0.57, 34.5, 40.75, 0.50, 0.75, 0.040),
    "thirteen": (13, 0.58, 25, 43.2, 0.46, 0.76, 0.04),
    "fifteen": (15, 0.54, 26, 43.4, 0.34, 0.82, 0.04),
    "sixteen": (16, 0.66, 41, 40.75, 0.5, 0.88, 0.04),
}
out = Path("results")
out.mkdir(exist_ok=True)
Path("frames").mkdir(exist_ok=True)


def grid(shape):
    if shape == "oval":
        return product(
            [8, 10, 12, 13, 15],
            [0.50, 0.54, 0.58, 0.62],
            [24, 27, 30, 34, 38],
            [40.5, 41.5, 42.5, 43.5, 44.5, 45.5],
            [0.38, 0.54],
            [0.74, 0.84],
            [0.04],
        )
    return product(
        [6 if shape == "hexagon" else 8],
        [0.44, 0.50, 0.56, 0.62, 0.68],
        [23, 27, 31, 35, 39],
        [39, 40, 41, 42, 43, 44, 45],
        [0.35, 0.55, 0.75],
        [0.3, 0.55, 0.8],
        [0.04],
    )


def run(shape, program, params, args, target, threads=12):
    env = dict(
        os.environ,
        OUTLINE=shape if shape in names else "round",
        OMP_NUM_THREADS=os.getenv("THREADS", str(threads)),
    )
    print(shape, program, target, flush=True)
    with (out / target).open("w") as stream:
        r = subprocess.run(
            ["./" + program, *map(str, args)],
            input="".join(" ".join(map(str, p)) + "\n" for p in params),
            text=True,
            stdout=stream,
            stderr=subprocess.PIPE,
            env=env,
        )
        if r.returncode:
            raise RuntimeError(r.stderr)
        if r.stderr:
            (out / (target + ".log")).write_text(r.stderr)


def read(shape, name):
    with (out / (shape + "-" + name + ".csv")).open() as f:
        return [{k: float(v) for k, v in row.items()} for row in csv.DictReader(f)]


def key(r):
    return int(r["n"]), *(r[x] for x in "tcpslg")


def best(shape):
    return key(max(read(shape, "rank"), key=lambda r: r["B"]))


def search(shape):
    run(
        shape,
        "search",
        grid(shape),
        [4096, 2501, 1, 38, 1e-5, 9, 2, 12, 1],
        shape + "-grid.csv",
    )
    a = read(shape, "grid")
    shortlist = list(
        dict.fromkeys(
            key(r)
            for metric in ["B", "score", "S"]
            for r in sorted(a, key=lambda r: -r[metric])[:12]
        )
    )
    run(
        shape,
        "search",
        shortlist,
        [131072, 2502, 1, 100, 1e-8, 9, 2, 12, 1],
        shape + "-rank.csv",
    )


def tests(shape, p):
    run(shape, "check", [p], [], shape + ".obj")
    run(
        shape,
        "search",
        [p],
        [32768, 3021, 20, 120, 1e-9, 9, 2, 12, 1],
        shape + "-validation.csv",
    )
    for test, tilt, step, mask in [
        ("axial", 0, 0, 12),
        ("tilted", 19, 2, 12),
        ("shadow", 9, 2, 20),
        ("small", 9, 2, 7),
        ("fine", 9, 0.5, 12),
    ]:
        run(
            shape,
            "search",
            [p],
            [16384, 3101, 8, 110, 1e-8, tilt, step, mask, 1],
            shape + "-" + test + ".csv",
        )
    if shape in names or shape == "thirteen":
        n, t, c, pa, s, lower, g = p
        run(
            shape,
            "search",
            product(
                [n],
                [t - 0.01, t, t + 0.01],
                [c - 0.5, c, c + 0.5],
                [pa - 0.2, pa, pa + 0.2],
                [s],
                [lower],
                [g],
            ),
            [65536, 3277, 1, 100, 1e-8, 9, 2, 12, 1],
            shape + "-tolerance.csv",
        )


def cuts():
    return dict(controls, **{n: best(n) for n in names})


if __name__ == "__main__":
    if "search" in sys.argv:
        for shape in names:
            search(shape)
    if "tests" in sys.argv:
        for shape, p in cuts().items():
            tests(shape, p)
    for mode in ["patch", "dense"]:
        if mode in sys.argv:
            for shape, p in cuts().items():
                run(
                    shape,
                    "patch",
                    [p],
                    [] if mode == "patch" else ["dense"],
                    shape + "-" + mode + ".csv",
                )
    if "render" in sys.argv:
        for shape, p in cuts().items():
            run(
                shape,
                "render",
                [p],
                ["frames/" + shape, 600, 2, 20, 20],
                shape + "-render.log",
            )

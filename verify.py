"""Reproduce the geometry tests and spot-check every validation table."""

import csv
import os
import subprocess
from pathlib import Path
from study import cuts, names, read

for name, p in cuts().items():
    env = dict(os.environ, OUTLINE=name if name in names else "round")

    def execute(program, *args):
        return subprocess.run(
            ["./" + program, *args],
            input=" ".join(map(str, p)) + "\n",
            env=env,
            check=True,
            text=True,
            capture_output=True,
        )

    obj = execute("check")
    assert (
        obj.stdout.splitlines()[1:]
        == Path("results", name + ".obj").read_text().splitlines()[1:]
    ), name
    print(name, obj.stderr.strip())
    result = execute("search", "32768", "3021", "1", "120", "1e-9", "9", "2", "12", "1")
    row = next(csv.DictReader(result.stdout.splitlines()))
    assert all(
        abs(float(row[k]) - v) < 1e-8 for k, v in read(name, "validation")[0].items()
    ), name
print("Geometry and first validation batches reproduced.")

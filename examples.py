"""Build the interactive article's color maps, change maps and exploded mesh."""

from study import cuts, run
from pathlib import Path
import json
import csv

root = Path("results")
name = "thirteen"
groups = {
    "Table": 3,
    "Girdle": 1,
    "Crown main": 2,
    "Upper half": 2,
    "Star": 2,
    "Pavilion main": 0,
    "Lower half": 0,
}
planes = list(csv.DictReader((root / (name + "-facets.csv")).open()))
verts = []
faces = [[], [], [], []]
i = 0
for ln in (root / (name + ".obj")).read_text().splitlines():
    if ln.startswith("v "):
        verts.append([round(float(s) / 3.25, 6) for s in ln.split()[1:]])
    if ln.startswith("f "):
        faces[groups[planes[i]["group"]]].append([int(k) - 1 for k in ln.split()[1:]])
        i += 1
assert i == 196
Path("frames/round13.json").write_text(
    json.dumps({"v": verts, "groups": faces}, separators=(",", ":")) + "\n"
)

for name, params in cuts().items():
    if name in ["reference", "thirteen", "fifteen", "hexagon", "sixteen"]:
        run(name, "examples", [params], [name, "frames"], name + "-render.log")

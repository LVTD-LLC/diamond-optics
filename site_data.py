"""Export a compact article data set using the completed results."""

import json
from pathlib import Path

src = json.loads(Path("results/summary.json").read_text())
labels = {
    "thirteen": "Round 13",
    "fifteen": "Round 15",
    "sixteen": "Round 16",
    "reference": "Round 8",
    "oval": "Oval",
    "hexagon": "Hexagon",
    "square": "Square",
    "rectangle": "Rectangle",
}
rows = []
for d in sorted(src, key=lambda x: -x["validation"]["B"]):
    ident = d["id"]
    n, t, c, p, s, lower, g = d["params"]
    a = d["validation"]
    root = "images/blog/diamonds/" + ident
    rows.append(
        dict(
            id=ident,
            label=labels[ident],
            facets=d["facets"],
            still=root + ".webp",
            studio=root + "-s.webp",
            dome=root + "-d.webp",
            light=round(100 * a["B"], 2),
            blocked=round(100 * a["blocked"], 2),
            down=round(100 * a["down"], 2),
            shadow=round(100 * d["shadow"]["B"], 2),
            fine=round(a["S"], 4),
            patch=round(d["dense"]["S"], 4),
            point_width=round(a["S"] * 200, 2),
            patch_width=round(d["dense"]["S"] * 200, 2),
            table=round(100 * t),
            depth=round(100 * a["depth"], 2),
            crown=c,
            pavilion=p,
            star=round(s * 100),
            lower=round(lower * 100),
        )
    )
Path("diamond_study.json").write_text(json.dumps(rows, indent=2) + "\n")

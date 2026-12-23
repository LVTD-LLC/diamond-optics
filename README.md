# Diamond optics

Which cut returns the most light, and which makes the strongest flashes? We ran a geometric-optics simulation of 31,075 designs across five outlines. The [interactive LVTD article](https://lvtd.dev/blog/diamond-cut-study/) lets you tilt the eight comparison stones together.

[Proofs and limits](PROOFS.md) · [Final numbers](results/summary.json) · [Geometry and ray tests](results/verification.txt) · [Ranking replay](results/replay.txt) · [Initial round study](round/README.md)

| Model and geometry | Brightness | Fine sparkle | Patch sparkle | 20° shadow |
|---|---:|---:|---:|---:|
| [Round 13](results/thirteen.obj) | 92.41% | 0.4396 | 0.3000 | 73.00% |
| [Round 15](results/fifteen.obj) | 91.90% | 0.4492 | 0.2898 | 78.06% |
| [Round 16](results/sixteen.obj) | 84.42% | 0.4705 | 0.2910 | 74.71% |
| [Hexagon](results/hexagon.obj) | 84.01% | 0.3962 | 0.3172 | 69.76% |
| [Oval](results/oval.obj) | 83.13% | 0.4587 | 0.2983 | 75.61% |
| [Clipped square](results/square.obj) | 82.97% | 0.3978 | 0.3090 | 74.65% |
| [Round 8, reference](results/reference.obj) | 78.96% | 0.3875 | 0.2977 | 60.87% |
| [Clipped rectangle](results/rectangle.obj) | 75.87% | 0.3916 | 0.3088 | 64.07% |

<p><img src="renders/thirteen.webp" width="31%" alt="Round 13"><img src="renders/hexagon.webp" width="31%" alt="Hexagon"><img src="renders/oval.webp" width="31%" alt="Oval"></p>

The most luminous design under our standard diffuse sky has a 58% table, a 25° crown and a 43.2° pavilion. The brightest under a larger viewer shadow was Round 15. When we integrated the flashes over 0.13 mm spots, the hexagon had the highest RMS change. These scores describe specific optical tests. We have no measurements from manufactured stones or human observers.

## Reproduce the results

Use Linux x86-64 with AVX2 and FMA, a C++20 GCC toolchain with OpenMP, make, libwebp development headers and Python 3.11 or newer. NumPy handles summaries and independent integration. Pillow only assembles animation strips.

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install -r requirements.txt
make -j4
python verify.py       # 160,000 geometry trials and a saved batch per model
python analysis.py     # check the CSVs, regenerate facet schedules and summary
python site_data.py    # compact article data, diamond_study.json
python replay.py       # recompute 99 finalists and integrate the spot kernel
python deep.py         # trace all 15 oval finalists up to 700 internal hits
```

The verifier compares exported coordinates to 12 significant digits. Floating-point libraries and compiler versions can affect exact geometry strings or the fate of rays near edges. The tests use assertions, so leave Python and C++ assertions enabled. To regenerate all experiments, run the following in a fresh checkout. These commands overwrite result files. Set THREADS to limit concurrency (default 12 for the study).

```sh
python study.py search tests patch dense
python deep.py
python analysis.py
python site_data.py
python motion.py       # 21 poses per model, two lighting modes
python study.py render # 600px studio and dome stills in frames/
```

The earlier round search has [separate instructions](round/README.md). Run those commands from round/. The round search used symmetry folding. The comparison above retraces the four round controls over their full polygons with fresh validation seeds. The patch study reuses the angular and radial draws from the earlier work, now mapping centers uniformly to each polygon. Expect small changes between the two reports.

## Experiment map

- [study.py](study.py) lists the grids, seeds, sample counts, thresholds and reference parameters. The first stage screened 23,950 distinct round designs. The extension adds 1,575 designs for each of three step-cut outlines and 2,400 oval brilliants. Equal weighting in the combined score means a geometric mean of brightness and fine sparkle. Each new family contributes up to 12 leaders per metric before deduplication. Re-rank on 131,072 pairs per candidate, then select the highest sampled brightness per family.
- [optics.hpp](src/optics.hpp) constructs planes, intersects convex solids and splits paths. [search.cpp](src/search.cpp) evaluates the two directions of each tilt pair with common sampling across designs. A standard validation uses 20 batches of 32,768 pairs per model. The extra conditions use eight batches of 16,384. CSV columns B, blocked, down and residual partition the initial weight. B60 counts only directions between the viewer shadow and 60° from the line of sight. Swide uses a wider spot.
- [patch.cpp](src/patch.cpp) combines three bands and nearby points before squaring the signal. Seven-point and 31-point checks use 12 batches of 2,048 and 1,024 pairs respectively. The 31-point spiral defines the reported patch score. Intervals in summary.json are paired 95% Student t half-widths vs the reference, calculated on batch means.
- [check.cpp](src/check.cpp) clips planes to polygons, checks a closed two-manifold, tests face IDs and distances against triangle intersections, and checks energy accounting including residual, Fresnel reciprocity and unit vectors. Per-facet CSVs specify outward azimuth, tilt from horizontal, plane offset and area. OBJ coordinates are in millimeters, with +Z toward the table.
- [render.cpp](src/render.cpp) traces red, green and blue separately. The studio scene uses rectangular panels and 38 pin lights. The diffuse image uses the scoring mask. Neither tone mapping nor WebP compression enters the scores. The motion frames have one spatial sample per pixel, so very small flashes can alias. The face-up stills have four samples per pixel.

## Geometry conventions

The nominal short span is 6.50 mm. The models differ in mass and face area. We compare mean radiance, not total flux. In the code one length unit equals 3.25 mm. All heights are measured from mid-girdle. The girdle ratio at the mains is 4%. The control and brilliant construction is documented in [the original study](round/README.md). The oval applies x → 1.25x to the entire brilliant. Thus c and p are pre-stretch inputs. Plane normals transform by the inverse transpose and are renormalized together with the plane offsets.

For a step cut the rim polygon has short half-span 1. The hexagon is regular with apothem 1. The square and rectangle have half-length 1 and 1.35 respectively, with 0.32 cut off along both edges at every corner. The two rows on each side are bounded by scaled copies of that polygon. With table ratio t and fractional breaks s and l, the crown break has scale r = 1 − (1 − t)s and height g + (1 − r)tan(c + 5°). The table adds height (r − t)tan(c − 5°). The pavilion break has scale 1 − l and depth g + l tan(p + 2°). The point culet adds depth (1 − l)tan(p − 2°). These slopes are defined along the short axis. Use the facet files for actual angles. All three winning step designs reached the smallest table and largest pavilion input tested. The grids do not establish optima beyond those bounds.

## Interactive illustrations

Run `make examples && python examples.py` from the repository root. Outputs go in `frames/`. The geometry file for the exploded diagram groups faces from the Round 13 OBJ by table, crown, girdle and pavilion. The gaps in the diagram are illustrative.

The 12° and 20° maps show face-up views. Each pixel mixes pale blue, navy and orange in proportion to the light that traces back to the dome, the viewer's shadow and below the horizon. Unresolved weight contributes black. For the flash examples the same points across the girdle are traced at −1° and +1° under the studio lights. Gold encodes absolute change in linear luminance before tone mapping. Both examples use the same nonlinear display curve. These are individual examples. The score tables average over many poses and spotlight positions.

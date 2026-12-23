# A 13-sector round brilliant for high light return

**Prototype choice** · 58% table, 25° crown and 43.2° pavilion, 46% stars, 76% lower halves, 4% girdle at the mains. Use a point culet. The nominal depth is 60.75% of diameter. The geometry is scaled to 6.50 mm and has 92 optical facets plus 104 vertical girdle facets.

[Original 3D geometry](bright.obj) · [Facet schedule](results/bright-facets.csv) · [Numerical verification](results/verification.txt) · [Expanded study](../README.md)

![Face-up comparison under the same simulated lights](preview.png)

## Decision

I would prototype the 13-sector design first. It returned **92.43%** of the bright dome's radiance to the viewer in the standard test. The conventional 8-sector reference returned **78.93%**. The gain comes from two places. Less light traced back below the horizon (2.22% vs 8.85%), and less came from the dark area occupied by the viewer (5.34% vs 12.18%). The brightness gain was **13.49 percentage points** with a paired 95% sampling interval of ±0.06 points.

The 15-sector alternative had the best geometric mean of brightness and fine-detail sparkle. The 16-sector cut generated the largest fine-scale fluctuations among the finalists. Both advantages depend on how much detail the viewer can resolve. A separate test blended nearby points and colors before measuring change. At the tested scale, the 13-sector stone kept essentially the reference's sparkle with a small increase. The 15-sector design fell slightly below the reference. This is the reason to prefer 13 sectors despite its second-place combined score among the five validated designs.

| Design | Brightness | Fine sparkle S | Patch S, 7 points | Patch S, 31 points | Combined |
|---|---:|---:|---:|---:|---:|
| [Reference 8](ref.obj) | 78.93% | 0.3872 | 0.3016 | 0.2977 | 0.5528 |
| [Alternate 8](eight.obj) | 84.71% | 0.4092 | 0.3102 | — | 0.5887 |
| [Brightness 13](bright.obj) | **92.43%** | 0.4397 | 0.3062 | **0.3001** | 0.6375 |
| [Balance 15](balance.obj) | 91.90% | 0.4491 | 0.2984 | 0.2898 | **0.6424** |
| [Sparkle 16](flash.obj) | 84.41% | **0.4702** | 0.3010 | — | 0.6300 |

The 13-sector design improved fine sparkle by 13.6%. The change at 31 points per patch was only +0.00237 ± 0.00178 in absolute S, roughly **+0.8%** relative. This is weak evidence of a practically visible difference. The 7-point run used 12 batches of 2,048 pairs. The denser check used 12 new batches of 1,024 pairs for the reference and the two leading high-brightness designs. Dashes mark designs outside that check. Intervals use paired batch differences and a two-sided Student t multiplier. They measure numerical sampling error only.

## Geometry and fabrication notes

| Design | Sectors | Table | Crown | Pavilion | Star | Lower half | Depth |
|---|---:|---:|---:|---:|---:|---:|---:|
| Reference | 8 | 57% | 34.5° | 40.75° | 50% | 75% | 61.86% |
| Alternate | 8 | 50% | 37° | 43.5° | 40% | 70% | 70.29% |
| Brightness | 13 | 58% | 25° | 43.2° | 46% | 76% | 60.75% |
| Balance | 15 | 54% | 26° | 43.4° | 34% | 82% | 62.50% |
| Sparkle | 16 | 66% | 41° | 40.75° | 50% | 88% | 61.86% |

At 6.50 mm the proposed cut is 3.948 mm deep. Its top table fits a 3.770 mm circle. The girdle varies from 0.225 to 0.260 mm. Its 13 sectors repeat every 27.69231°. Adjacent crown and pavilion mains share an azimuth. With an odd sector count a main faces an inter-sector boundary across the axis. This changes where a twice-reflected ray lands. The simulation includes the intervening half facets explicitly.

| Group | Count | Angle to girdle plane | Azimuth within sector |
|---|---:|---:|---:|
| Table | 1 | 0° | — |
| Crown main | 13 | 25° | 0° |
| Star | 13 | 20.59001° | 13.84615° |
| Upper half | 26 | 27.20064° | 6.92308° and 20.76923° |
| Pavilion main | 13 | 43.2° | 0° |
| Lower half | 26 | 43.67061° | 6.92308° and 20.76923° |
| Girdle | 104 | 90° | 1.73077° + multiples of 3.46154° |

The [facet CSV](results/bright-facets.csv) supplies outward normal azimuths, plane offsets from the origin in mm and areas. Azimuth runs counterclockwise from +X looking down the +Z axis. A 360° entry is equivalent to 0°. For tilt α and azimuth φ the unit normal is (sin α cos φ, sin α sin φ, ±cos α), with negative Z on the pavilion. A point x on the facet satisfies normal · x = offset. The nominal origin is at mid-girdle. The [OBJ](bright.obj) uses mm by convention. A cutter should check machine indexing, tolerances, material yield and durability before committing rough. This is an unmounted optical prototype. No stone was cut or graded.

For reproducible proportions let the girdle radius be 1, the table circumradius t, the sector half-angle a = π/N and the girdle ratio g = 0.04. At the mains the two girdle edges are at heights ±g. Crown and pavilion angles are c and p.

- Table height = g + (1 − t) tan c. Culet height = −g − tan p.
- Total depth / diameter = g + [(1 − t) tan c + tan p] / 2.
- The star junction lies on the angular bisector at radius r = t cos a + s(1 − t cos a), where s is the projected star fraction. Its height is g + (1 − r cos a) tan c.
- The lower junction has radius 1 − l and height −g − [1 − (1 − l) cos a] tan p, where l is projected lower-half length.
- Each sector contributes one crown main, one star, two upper halves, one pavilion main, two lower halves and eight girdle planes. The intersection of their inward half-spaces and the table forms the solid.

The [sensitivity sweep](results/sensitivity.csv) varied the table by ±1 percentage point, crown by ±0.5° and pavilion by ±0.2°, including the nominal setting along each axis. Over 27 combinations brightness ranged from 89.77% to 92.42% and S from 0.4339 to 0.4396. These are coordinated, symmetric changes. Independent facet errors could have different effects.

## Lighting, physics and objective

The design problem needs a specified viewer and light field. In a uniform, unobstructed sphere of constant radiance, a passive lossless cut cannot create brighter radiance in air. Each traced contribution is a nonnegative weight times an external radiance. Its weights sum to at most one. Under a fully uniform field, all designs that release all the light give the same brightness and zero moving contrast. A room with directional lights rewards different paths. This is why a universal guarantee of maximum sparkle and brightness is unavailable.

The method follows the distinction between brightness, colored fire and scintillation in [GIA cut research](https://www.gia.edu/diamond-cut/cut-grade-research-background) and the use of diffuse and directional lighting in [GIA's discussion of virtual facets](https://www.gia.edu/gia-news-research/virtual-facet-patterns-and-diamond-design). The metrics below are specific to this experiment. They do not predict a GIA cut grade.

**Sampling.** Reverse orthographic rays cross points sampled uniformly in the polygon at mid-girdle. This establishes a common projected aperture and excludes the thin silhouette beyond its projection at tilt. The same point is used at both poses. The tilt center is uniform from −9° to +9°, with poses at ±1° around it and a uniformly random horizontal orientation. The observer sits at the center of a dark 12° half-angle cone. A uniformly bright hemisphere surrounds the viewer outside the cone, and the lower hemisphere is black. Direct facet reflections count. B is mean returned radiance divided by unit bright-sky radiance, including both poses. It is not the fraction of all incident power reflected by the stone.

**Material.** The solver uses the [Peter dispersion formula](https://refractiveindex.info/?shelf=main&book=C&page=Peter) with wavelength λ in micrometres.

    n² = 1 + 0.3306 λ² / (λ² − 0.175²) + 4.3356 λ² / (λ² − 0.106²)

At 589.3 nm the model gives n = 2.41726, critical internal angle asin(1/n) = 24.437° and normal-incidence reflection [(n−1)/(n+1)]² = 17.20%. The final tests sample 630, 550 and 460 nm with probabilities 0.2126, 0.7152 and 0.0722 as a three-band approximation to luminance. These weights are a display-based approximation. The studio renders trace all three bands and tone-map equally across designs.

**Interfaces.** Each encounter uses Snell's law, n₁ sin θᵢ = n₂ sin θₜ. With η = n₁/n₂, u = cos θᵢ and v = √[1 − η²(1 − u²)], the unpolarized Fresnel reflectance is

    F = ½ [ ((ηu − v)/(ηu + v))² + ((u − ηv)/(u + ηv))² ].

A negative radicand produces total internal reflection. At the first surface the solver records F and transmits 1 − F into the diamond. At each internal encounter it records the transmitted share and continues with the reflected share. The radiance index factors cancel between entry and exit into air. Remaining weight is tracked as residual. The model assumes smooth planar facets without inclusions, absorption, fluorescence, interference, polarization memory or a setting.

**Moving flashes.** For a random spotlight centered on unit direction q, use L(d,q) = exp[k(d·q − 1)] with k = 365, roughly a 3° Gaussian width. Mask directions outside the lit dome. For each pose Y is the sum of L over active exit directions d weighted by their Fresnel shares. Define

    S² = E[(Y₁ − Y₂)²] / (2 E[L(d,q)²]).

The denominator uses a fixed unmasked direction. The expectation over the spot center is analytic for q uniform over the sphere. Integrating exp(v·q) gives sinh(|v|)/|v|. Thus the normalized correlation of two directions is K = sinh(2kh) / [h sinh(2k)], h = √[(1 + dᵢ·dⱼ)/2]. For signed weights w, positive at the first pose and negative at the second, accumulate ½ Σᵢⱼ wᵢ wⱼ Kᵢⱼ. Average before taking the square root within each batch. The implementation uses exp[2k(h−1)]/h for nearby directions and skips negligible terms below a dot-product cutoff. [Independent quadrature](src/verify.py) checks this approximation.

The fine-detail statistic averages squared changes at individual positions and wavelengths. The patch test first combines the three bands and samples a disk of radius 1% of diameter around each center. Centers lie within 97.5% of the girdle radius. A 7-point rule and a 31-point spiral sample this disk. It is a resolution sensitivity test, not a calibrated model of human vision. The combined score √(B S) weights proportional changes equally. Fire, apparent flash size, contrast preference and perceived beauty require separate evaluation.

## Search and guarantee

| Stage | Designs including repeats | Pairs per design | Wavelengths | Maximum internal hits |
|---|---:|---:|---|---:|
| [Broad grid](results/grid.csv) | 14,176 | 4,096 | 555 nm | 32 |
| [Extended grid](results/extend.csv) | 7,738 | 6,144 | 555 nm | 38 |
| [Local refinement](results/refine.csv) | 2,405 | 12,288 | Three bands | 55 |
| [Final ranking](results/finalists.csv) | 95 | 131,072 | Three bands | 100 |
| [Independent validation](results/validation.csv) | 5 | 655,360 | Three bands | 120 |

The staged search screened **23,950 distinct geometries** with 7 to 16 sectors. Its range included tables from 44% to 66%, crown angles from 23° to 42° and pavilion angles from 38° to 44.25°. The precise grids, filters, common random seeds, and selection steps are in [study.py](src/study.py). The reference uses conventional proportions chosen for this comparison. It is not representative of every high-quality 8-sector stone.

**A bounded result for the 95 finalists.** On the same fixed final sample, the 13-sector design scored 0.92414085. Even assigning every untraced share of every other finalist to bright sky gives a best competitor upper bound of 0.92374019. Thus no completion of the truncated paths can reverse the sampled brightness ranking, assuming the computed intersections and weights. Floating-point error is tested separately, without a formal verification claim.

**Uncertainty beyond that sample.** For the fixed shortlist, each pair's mean brightness is in [0,1]. Treating the fresh pseudorandom draws as independent, Hoeffding's inequality and a union bound over 95 designs give a simultaneous 95% half-width of

    ε = √[ln(2 × 95 / 0.05) / (2 × 131072)] = 0.00560746.

The true model brightness of the best of these 95 therefore exceeds the selected design's by at most 0.92374019 − 0.92414085 + 2ε ≈ **1.09 percentage points** with at least 95% confidence, rounded up. This bound allows near ties. It excludes designs screened out in earlier rounds and all untested shapes. It says nothing about variations in real lighting or manufacture.

### Sensitivity to the viewer

| Test | Reference B | 13-sector B | Reference S | 13-sector S |
|---|---:|---:|---:|---:|
| Standard | 78.93% | 92.43% | 0.387 | 0.440 |
| Stationary face up | 76.08% | 90.45% | — | — |
| Tilt up to ±20° | 81.58% | 91.83% | 0.396 | 0.430 |
| 20° shadow | 60.79% | 73.02% | 0.337 | 0.393 |
| 7° shadow | 87.56% | 95.04% | 0.395 | 0.441 |
| 0.5° tilt step | 78.91% | 92.41% | 0.168 | 0.200 |

Each extra test uses 8 batches of 16,384 pairs per design. The 13-sector design also returned 89.66% vs 65.08% when the bright dome ended 60° from the line of sight. A broader spotlight with k = 100 gave fine-detail S of 0.363 vs 0.310. See [summary.json](results/summary.json) for all five designs. B60 and Swide denote those two extra tests.

### Implementation and replay

The [Rattle example](https://github.com/anthropics/rattle/blob/main/rattle/examples/ray_tracer/README.md) verifies a model of mirrors and matte surfaces. This project uses its own C++ dielectric tracer with AVX2 intersection tests. [check.cpp](src/check.cpp) independently clips facet polygons, checks a closed two-manifold with Euler characteristic 2 and compares 20,000 random first hits per exported model with direct triangle intersections. All 100,000 matched. The maximum absolute energy discrepancy including residual was below 10⁻¹⁴. [Checks](results/checks.txt) and [final replay](results/verification.txt) are included.

The build script produces a standalone HTML file. The two lighting modes use 41 precomputed poses at half-degree intervals per design with 2 × 2 spatial samples per pixel and three wavelengths. The studio scene has a fixed set of broad panels and 38 white pin lights. Its tonemapping and WebP compression are for display only. All measurements use linear ray weights. The draggable 3D diagrams use the exported polygon geometry. The dark controls draw on [Shadcn Admin's appearance page](https://shadcn-admin.netlify.app/settings/appearance), and the numerical table uses right alignment and light dividers as in [Tabler's invoice](https://preview.tabler.io/invoice.html).

Run from this directory on x86-64 Linux with AVX2, FMA, GCC supporting C++20 and OpenMP, libwebp headers, Python 3 and NumPy. Set OMP_NUM_THREADS to control parallelism. The optional movie uses FFmpeg with libx264, drawtext and Liberation fonts.

```bash
make -j4
# Replay the 95 finalist scores and check saved measurements
python src/verify.py

# Recompute the complete experiment, in order
python src/study.py grid extend refine finalists validate patch dense sensitivity
python src/stats.py
python src/geometry.py

# Rebuild the visuals. Start with an empty frames directory after changing inputs.
python src/frames.py
python src/build.py
bash src/movie.sh
# Optional browser checks with Python Playwright and system Chromium
python lab/test.py
```

The grid search and frame rendering can take several minutes. Files are overwritten by the corresponding run. The locally generated comparison, video and included result files work without a compiler or network connection.

# What the numbers establish

These are mathematical arguments about the model. The implementation uses double precision and empirical cross-checks. The arguments assume the ray intersections and Fresnel coefficients are evaluated correctly. No theorem about a real diamond or the global optimum over all shapes follows.

## 1. Returned radiance has an upper bound

We use a lossless isotropic dielectric surrounded by air. For wavelength λ in micrometers the [Peter dispersion relation](https://refractiveindex.info/?shelf=main&book=C&page=Peter) gives

    n² = 1 + 0.3306 λ² / (λ² − 0.175²) + 4.3356 λ² / (λ² − 0.106²).

For incidence from n₁ into n₂ let η = n₁/n₂ and u = cos θᵢ. Snell's law yields v = cos θₜ = √(1 − η²(1 − u²)). A negative radicand means total internal reflection. At 589.3 nm the diamond to air critical angle is asin(1/n) ≈ 24.44°. Otherwise the unpolarized Fresnel reflectance is

    F = ½ [ ((ηu − v)/(ηu + v))² + ((u − ηv)/(u + ηv))² ].

For nonnegative a and b, |a − b| ≤ a + b. Both squared ratios therefore lie in [0,1] away from degenerate grazing incidence. Reflection and transmission partition the weight. The radiance index factors at entry and exit cancel because both external endpoints are in air. The code approximates the light as unpolarized at every interaction and ignores polarization memory.

Trace backwards from the eye. At the first surface assign weight F to the direct reflection and 1 − F to the transmitted ray. At each internal encounter a ray of weight w escapes with weight w(1 − F) and retains wF. Thus after any number of steps the escaped weights plus the remaining weight R sum to one by induction. A convex stone admits no further intersection after escape except at degenerate tangencies.

Let M(d) be one for directions in the bright dome and zero elsewhere. The computed brightness b = Σ wᵢ M(dᵢ) obeys

    b ≤ b∞ ≤ b + R ≤ 1.

The same inequality holds under averaging. It is conservative even if some trajectories stay trapped. Under a uniform full sphere all fully escaping cuts tie and have no moving contrast. An optimum needs a specified light field and observer.

## 2. Sampling the aperture

At z = 0, connect the center to each pair of adjacent rim vertices xᵢ and xᵢ₊₁. Select triangle i with probability proportional to the Z component of xᵢ × xᵢ₊₁. Within its cumulative probability interval the rescaled conditional variate v is uniform on [0,1]. For independent uniform U, set r = √U. Return r[(1 − v)xᵢ + v xᵢ₊₁]. The absolute Jacobian in (r,v) is r times twice the triangle area. The density of r is 2r, so the resulting density is constant over the polygon. For a fixed pose orthographic projection of this plane multiplies all areas by the same cosine. This samples a common central aperture, excluding the small parts of a tilted silhouette beyond the projected mid-girdle.

The viewing azimuth is uniform. Tilt centers are uniform on [−9°,9°] with poses one degree to either side. The two poses use the same material-plane point, light field and wavelength. The standard dark cone has half-angle 12°. The horizon and the cone are fixed in the observer frame. We use 630, 550 and 460 nm with weights 0.2126, 0.7152 and 0.0722 as a three-band approximation. A bounded display-space proxy cannot represent the complete visual system.

## 3. Integrating a moving flash

We use a random spotlight center q uniform on the sphere and a soft beam L(d,q) = exp[k(d·q − 1)], k = 365. The mask M still applies. Let Y be the sum of exit weights times M and L. Define S² = E[(Y₁ − Y₂)²] / (2 E[L(d,q)²]) where the denominator uses one unmasked direction. It measures response to motion. A dark constant field and a bright constant field both score zero.

Rotate the polar axis to any vector a. The cosine z is uniform on [−1,1], so E[exp(a·q)] = ½ ∫ exp(|a|z) dz = sinh(|a|)/|a| over that interval, with the continuous limit 1 at zero. Apply this twice to the normalized product of two beams. With h = |dᵢ + dⱼ|/2 the exact correlation is

    Kᵢⱼ = sinh(2kh) / [h sinh(2k)].

The factor exp(−2k) cancels. Denote the two sets of masked weights by a single signed list w, positive for the first pose and negative for the second. Expanding the square gives S² = E[½ Σᵢⱼ wᵢ wⱼ Kᵢⱼ]. No individual lamp placement determines the reported score. The implementation uses exp[2k(h − 1)]/h for nearby directions. At the cutoff dᵢ·dⱼ = 1 − 72/k, h = √(1 − 36/k), so 2k(h − 1) ≤ −36. The exact kernel increases with h because sinh(x)/x increases for positive x. The discarded terms have K below 3 × 10⁻¹⁶ for k in {100,365}. The [quadrature check](replay.py) tests both beam widths at seven angular separations.

For the patch score the signed list includes weights for all wavelengths and all 31 sites before squaring. Patch centers use a polygon scaled by 0.975 to keep the 0.02-unit-radius disk inside the rim. A site at index j uses radius 0.02√((j+½)/31) and azimuth j × 2.39996323 radians. This statistic is a sensitivity test. Viewers may also care about flash size, color, regularity and contrast. For related background see [GIA on virtual facets](https://www.gia.edu/gia-news-research/virtual-facet-patterns-and-diamond-design).

## 4. What wins on fixed samples

In each family, compare the leader's lower bound to the largest competitor upper bound, including the full untraced share. On seed 2502, each design has 131,072 pairs.

| Family | Shortlist | Hits allowed | Leader lower | Largest other upper |
|---|---:|---:|---:|---:|
| Hexagon | 29 | 100 | 0.840042 | 0.832760 |
| Clipped square | 28 | 100 | 0.828706 | 0.827390 |
| Clipped rectangle | 27 | 100 | 0.758676 | 0.746821 |
| Oval | 15 | 100 | 0.830560 | 0.833062 |
| Oval, same samples | 15 | 700 | 0.832530 | 0.831592 |

The oval intervals initially overlap. Repeating the complete oval shortlist with a deeper trace resolves that ambiguity on these rays. The common eight-model comparison keeps the same 120-hit limit and new samples for all shapes. The oval's 0.258 percentage point residual is the largest in the standard comparison. It is small relative to the gap to Round 13 and large relative to some gaps among the middle designs. Compare the [rank replay](results/replay.txt) and [deeper trace](results/oval-deep.csv). The [original round proof](round/README.md) applies to a different sample and shortlist.

## 5. Sampling uncertainty for the eight designs

After selection, each design received 655,360 fresh validation pairs. For each pair let X in [0,1] be the mean of the two infinite-trace brightness values. If the pseudorandom draws are treated as independent, Hoeffding's inequality and a union bound give

    P(any |sample mean − expectation| > ε) ≤ 2m exp(−2Nε²)
    ε = √[ln(2m/0.05)/(2N)] ≈ 0.00210    (m = 8, N = 655360).

Common random numbers across stones do not require independence between stones for the union bound. Subtract ε from the highest lower bound and add ε to each competitor's upper bound. Round 13 has at least 0.924134 − 0.00210. Round 15, the closest competitor, has at most 0.918975 + 0.000035 + 0.00210. The former exceeds the latter. At this confidence level Round 13 leads these eight in expected brightness under the specified model. This calculation accounts for path truncation and Monte Carlo sampling. It does not cover untested designs, physical assumptions or numerical implementation errors.

The narrower paired intervals in the article are a separate estimate. They use the differences of batch statistics, with a Student t multiplier. They describe Monte Carlo variation conditional on the specified trace limits. They do not measure whether a person would notice a difference.

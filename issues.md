# Codebase & PDF Issues Report

Analysis of the `bracu-monstars-template` repository, compilation against `content/contest/template.cpp` and a standard KACTL preamble, LaTeX build logs, and visual inspection of all 26 pages of `kactl.pdf` (plus `kactl_colored.pdf`).

---

## 1. Critical Algorithmic & Runtime Bugs (Included in `kactl.pdf`)

1. **`content/geometry/minkowskiSum.h` (lines 26–27) — Swapped bounds (`sz(q)` / `sz(p)`)**
   ```cpp
   if(c >= 0 && i < sz(q) - 2) ++i;
   if(c <= 0 && j < sz(p) - 2) ++j;
   ```
   `i` indexes `p` and `j` indexes `q`, so these bounds are reversed. Whenever `|p| != |q|`, this causes out-of-bounds access or an infinite loop.

2. **`content/various/Dates.h` (lines 9–26) — Incompatible epochs between `date_to_int` and `int_to_date`**
   `date_to_int(2025, 8, 28)` returns `739491` (Rata Die / year 0 epoch), while `int_to_date` uses the Julian Day Number inverse (`z + 68569`) without the JDN offset (`+1721119`), turning `739491` into `(-2687, 5, 24)` — off by 4,712 years.

3. **`content/graph/BlockCutTree.h` (lines 13–23) — Multiple bugs**
   - `art[u] = in[u] > 1 or in[v] > 2;` falsely marks the DFS root of **every connected component after the first** as an articulation point (since `ptr` is never reset, `in[root] > 1` is always true).
   - `vector<int> tree[N]` is too small if `N` is max vertices — a block-cut tree can have up to `2n - 3` nodes (`ncut + cur`), causing out-of-bounds writes.
   - Isolated vertices are pushed onto `st` and never assigned to any block (`id[i] = 0`).

4. **`content/graph/CentroidDecomp.h` (lines 13–14) — Off-by-one out-of-bounds on `dist`**
   With 1-indexed height (`h = 1` at root) and `H = __lg(N)`, a tree of size $N = 2^k$ (or e.g. $N = 10^5$, `H = 16`) can reach height `H + 1`, writing `dist[u][H + 1]` out of bounds on `dist[N][H + 1]`. Needs `dist[N][H + 2]`.

5. **`content/graph/HLD-ruhan.h` (lines 6–69) — Half-open `[l, r)` vs inclusive `[l, r]` mismatch**
   The description states the segment tree must take half-open `[l, r)`, but `process_path` calls `op(tree_pos[root[v]], tree_pos[v])` and `op(tree_pos[u], tree_pos[v])` (inclusive `[l, r]`). Using a `[l, r)` segment tree silently drops the last node of every heavy chain.

6. **`content/data-structures/Lichao.h` (lines 13–49) — Unsorted/empty input & OOB query**
   - Constructor assumes `_xl` is already sorted (undocumented) and calls `xl.back()` (UB if empty).
   - `query(x)` does `lower_bound` without checking `i == n`; if `x > xl.back()`, `i += n - 1` accesses `dat[2*n - 1]` (out of bounds).

7. **`content/number-theory/LinearSieve.h` (lines 14–20) — Broken divisor-count formula**
   Sets `func[p] = 1, cnt[p] = 1` and `func[i * p] = func[i] / cnt[i] * (cnt[i] + 1)`, which computes $\prod e_i$ instead of divisor count $d(n) = \prod (e_i + 1)$ (returns `1` for squarefree numbers).

8. **`content/geometry/Voronoi.h` (lines 34–76) — Compile errors + degenerate ray bug**
   - Calls `delaunay::triangulate(pts)`, but `FastDelaunay.h` has no `delaunay` namespace.
   - Calls `ccCenter` without including `circumcircle.h`.
   - On a right triangle (`(a-c).dot(b-c) == 0`), `get_vertex(x) == mid(a, b)`, so the infinite Voronoi ray direction becomes `(0, 0)`.

9. **`content/geometry/warsawGeo3D.h` (lines 39–43, 152, 178, 181) — Negative-scalar division crash, `NaN`, missing macro**
   - `P3::operator/` and `operator/=` check `assert(a > kEps)` instead of `assert(abs(a) > kEps)`, crashing on division by any negative scalar.
   - Uses undefined `REP(i, n)` macro (lines 152, 178, 181).
   - `Angle` / `SphAngle` call `acos(...)` without clamping to `[-1, 1]` (risk of `NaN`), `DisLineLine` has `// parallel FIXME`, and `intersect(Sphere, Sphere, Sphere)` has `// Bardzo podejrzana funkcja` ("Very suspicious function").

10. **`content/data-structures/FenwickTree.h` (line 21) — UB when `n == 0`**
    `1 << __lg(n)` triggers `__builtin_clz(0)` UB if `n == 0` (which `FenwickTree2d.h` can construct via `ft.emplace_back(sz(v))`).

11. **`content/numerical/FastFourierTransform.h` (lines 44–55) — Misleading inline comments**
    The added inline comments for complex convolution omit `reverse(out.begin() + 1, out.end())` before the inverse `fft(out)` (it is mentioned in the Description, but omitted in the inline steps).

12. **`content/strings/PalindromicTree.h` (lines 31–32) — Missing sentinel requirement**
    Usage only says `S := 1-indexed string`; if `s[0] == s[1]` (not a unique sentinel char outside the alphabet), the even root creates a bogus length-2 palindrome at `i = 1`.

13. **`content/strings/Hashing.h` & `content/strings/HashingDynamic.h`**
    - Fixed bases/moduli (hackable on anti-hash tests); in `Hashing.h` (lines 22–24), bases `101, 103` are smaller than ASCII `'z'` (`122`).
    - `HashingDynamic.h` (line 41) returns undeclared `pll` (compile error), and `if (c_add < 0) c_add = (c_add + M) % M;` (line 14) stays negative if `c_add < -M`.

14. **`content/number-theory/Mint.h` (lines 8–37) — Asymmetric operators & edge cases**
    - Binary operators (`+`, `-`, `*`, `/`, `==`, `!=`) are member functions rather than `friend`s, so `1 + m` or `2 * m` fails to compile.
    - `pow(negative)` silently returns `1`, `Mint(0).inv()` silently returns `0`, and `operator+`/`-` do full `% MOD` divisions instead of conditional subtract/add.

15. **`content/various/variableBitset.h` (lines 8–14) — Infinite recursion & `#define int long long` error**
    - If `n > 1'000'000`, `solve<1'000'000>(n)` recurses infinitely at runtime.
    - `min(2*N, 1'000'000)` fails to compile under `#define int long long` (`min(long long, int)`).

16. **`content/geometry/lineEquation.h` (lines 8–19)**
    Missing `#include "Point.h"`, uses non-templated `Point` (won't compile with `Point<T>`), and divides by zero if `p == q`.

---

## 2. Severe `template.cpp` Incompatibilities (80 / 177 Headers Fail to Compile)

Because `content/contest/template.cpp` defines **`#define int long long`** and **`template <typename T1, typename T2> using P = pair<T1, T2>;`**, many headers fail to compile or silently break when pasted into `template.cpp`:

1. **`using P = pair<T1, T2>;` collides with `typedef Point<...> P;` / `typedef array<double, 2> P;` in 19 headers**:
   - `content/geometry/CircleIntersection.h`
   - `content/geometry/CirclePolygonIntersection.h`
   - `content/geometry/ClosestPair.h`
   - `content/geometry/ConvexHull.h`
   - `content/geometry/FastDelaunay.h`
   - `content/geometry/HullDiameter.h`
   - `content/geometry/InsidePolygon.h`
   - `content/geometry/ManhattanMST.h`
   - `content/geometry/MinimumEnclosingCircle.h`
   - `content/geometry/PointInsideHull.h`
   - `content/geometry/PolygonCenter.h`
   - `content/geometry/PolygonCut.h`
   - `content/geometry/PolygonUnion.h`
   - `content/geometry/SegmentDistance.h`
   - `content/geometry/Voronoi.h`
   - `content/geometry/circumcircle.h`
   - `content/geometry/kdTree.h`
   - `content/geometry/linearTransformation.h`
   - `content/numerical/HillClimbing.h`

2. **`#define int long long` causes hard compile errors in**:
   - `content/data-structures/HashMap.h` & `content/data-structures/OrderStatisticTree.h`: Including `<bits/extc++.h>` *after* `#define int long long` triggers `'long long long' is too long` and duplicate overload errors in `<ext/pointer.h>`.
   - `content/number-theory/FastEratosthenes.h`, `content/numerical/FastFourierTransformMod.h`, `content/geometry/hplane-cpalg.h`: Functional casts `int(...)` / `ll(...)` expand to `long long(...)` (syntax error).
   - `content/strings/MinRotation.h`, `content/strings/SuffixArray.h`, `content/graph/MaximumClique.h`, `content/various/FastKnapsack.h`, `content/various/variableBitset.h`: `max(0, ...)` / `min(..., 1'000'000)` fail template deduction (`int` vs `long long`).

3. **`#define int long long` causes silent sentinel bugs**:
   `content/data-structures/SegmentTreeKACTL.h` (`unit = INT_MIN`), `content/graph/GlobalMinCut.h`, and `content/graph/WeightedMatching.h` use `INT_MAX`/`INT_MIN` even though `int` is `long long`.

4. **Other template / contest-setup bugs**:
   - `content/contest/template.cpp` (lines 7–8): `#pragma gcc optimize("o3,unroll-loops")` and `#pragma gcc target(...)` use lowercase `gcc` and `o3` — GCC pragmas are case-sensitive (`GCC`, `O3`), so uncommenting them does nothing / warns.
   - `content/contest/stdc++.h` (lines 31–33) vs `template.cpp` (lines 12–14) vs `cf.sh` (line 3): `cf.sh` defines `-DDeBuG`, `stdc++.h` defines `dbg(...)` only under `#ifdef DeBuG` with **no `#else #define dbg(...)`** (submitting with `dbg(...)` causes a CE on judge), while `template.cpp` guards `#ifndef debug` (different macro name).
   - `content/contest/instructions.txt` (lines 2–4): Creates `cp/bits/` then says `cd cp` and `Type stdc++.h` without specifying `bits/stdc++.h`.
   - `content/data-structures/SegmentTree.h` (lines 65–68): `struct node` defines `node() {}`, disqualifying aggregate initialization, so `return {sum + obj.sum, 0};` fails to compile as printed.
   - `content/various/Random.h` (lines 11–19): Redundant with `template.cpp`'s `mt19937_64 rng`, collides on `rng`, and references undeclared `lo`, `hi`, `rng_64`, `vec`.
   - `content/graph/GeneralMatching.h` (line 13) — **Broken PDF dependency**: Calls `matInv` from `content/numerical/MatrixInverse-mod.h`, which is commented out in `content/numerical/chapter.tex` and missing from `kactl.pdf`.
   - `content/graph/MinCostMaxFlow.h` (line 12): Uses `__gnu_pbds::priority_queue`, while `#include <bits/extc++.h>` is commented out in the source (printed via `include-line`, which hits the `#define int long long` conflict if placed below `template.cpp`).
   - On GCC 16 (`g++ 16.2.1`), `<bits/stdc++.h>` no longer implicitly provides `assert`, so 20+ headers fail without `#include <cassert>`.

---

## 3. PDF & Layout Issues (`kactl.pdf` & `kactl_colored.pdf`)

1. **Stale `kactl_colored.pdf`**
   Last built **Aug 28, 2025** — still has the old team name **BRACU_Crows** (Arman Ferdous, Ruhan Habib, Md Mazed Hossain), **ICPC World Finals 2025 - Baku**, and lacks all BRACU_Monstars updates.

2. **Page count (26 PDF pages = Cover Page 0 + Pages 1–25)**
   Verify whether ICPC Dhaka Regional counts the cover page toward the 25-page limit — if yes, the PDF is 1 page over the limit.

3. **Broken & missing page headers (caused by `header.tmp` / multicol marks)**
   - **PDF p. 2 (Page 1)** has **no page header or page number**; all Contest filenames (`instructions cf hash stdc++ template stress rte cf`) shifted onto **PDF p. 3 (Page 2)**, which is entirely Mathematics.
   - **Severe header text collisions** where the centered filename list overlaps directly on top of `BRACU_Monstars` on **PDF p. 7 (Page 6)**, **PDF p. 15 (Page 14)**, **PDF p. 17 (Page 16)**, and **PDF p. 18 (Page 17)** (`content/tex/preprocessor.py` line 225 only shrinks the header font from 10pt to 8pt when `header_length > 150`, which is too high for 4-column landscape with `BRACU_Monstars`).
   - `content/tex/kactlpkg.sty` (lines 67–68) cleans `build/header.tmp`, whereas `content/tex/preprocessor.py` (line 52) reads/writes `./header.tmp` in the repo root (leaving an empty `header.tmp` behind and risking stale header state after failed builds).

4. **Severe overlapping text in `kactl.pdf`**
   - **PDF p. 3 (Page 2), Column 4 (`2.10 Probability theory`)**: Formulas $\mu = \frac{1}{p}, \sigma^2 = \frac{1-p}{p^2}$, $\mu = \frac{a+b}{2}, \sigma^2 = \frac{(b-a)^2}{12}$, and $\mu = \frac{1}{\lambda}, \sigma^2 = \frac{1}{\lambda^2}$ overlap directly on top of the `Poisson distribution`, `Exponential distribution`, and `Normal distribution` headings.
   - **Hash/line-count captions (`\rightcaption`) collide with the last line of Description/Usage/Time** on at least 14 listings: `HashMap.h` (p. 4), `FastFourierTransform.h` (p. 7), `IntegrateAdaptive.h` & `Simplex.h` (p. 9), `ModInverse.h`, `ModMulLL.h`, `phiFunction.h` (p. 10), `BlockCutTree.h` (p. 14), `MaximalCliques.h`, `MaximumClique.h`, `BinaryLifting.h` (p. 15), `HLD-ruhan.h`, `LinkCutTree.h` (p. 16), `sphericalDistance.h` (p. 22), and `Dates.h` (p. 26). Root cause: `content/tex/kactlpkg.sty` line 356 applies `\vspace{-5pt}` whenever there is no `\leftcaption`.

5. **Overfull boxes overflowing columns / margins** (confirmed in `build/kactl.log` and visually)
   - **PDF p. 3 (Page 2), Col 2**: $\int x \sin ax$ and $1^4 + \dots + n^4 = S_4$ cross into the column divider.
   - **PDF p. 9 (Page 8), Col 1**: `Tridiagonal.h` formula crosses into the column divider.
   - **PDF p. 11 (Page 10), Col 4**: Catalan numbers sequence overflows past the right page margin.
   - **PDF p. 25 (Page 24), Col 4**: `signal(SIGSEGV, [](int) { _Exit(0); });` overflows past the right page margin.

6. **Formatting / rendering blemishes**
   - `content/geometry/hplane-cpalg.h` (line 7, PDF p. 21): `Usage:` and `Status:` are on the same line as `Description:` after `\vspace{3mm}`, so `Usage: Status:` is printed literally inside the Description followed by a blank gap.
   - Orphaned filenames at the bottom of columns: `Integrate.h` (p. 9 Col 2), `FastSubsetTransform.h` (p. 7 Col 3), `WeightedMatching.h` (p. 13 Col 3), `KnuthDP.h` (p. 25 Col 3).
   - `content/strings/chapter.tex` (line 6, PDF p. 24): `EERTREE.png` is rotated 90° (`\rotatebox{90}`), making labels sideways.
   - `content/geometry/CirclePolygonIntersection.h` (PDF p. 18): Left caption prints `"../../content/geometry/Point.h"` instead of `"Point.h"`.

---

## 4. Mathematical Formulas & Text Typos in `chapter.tex`

- **`content/combinatorial/chapter.tex`**:
  - Sums of powers writes `$\sum_{i=1}^n n^m$` instead of `$\sum_{i=1}^n i^m$`.
  - Stirling numbers of the first kind writes `c(8,k) = 8, 0, 5040, 13068, ...` — has a stray leading `8,` (10 values for $k=0..8$; should start with `0, 5040, ...`).
  - Typo: `binary trees with with $n+1$ leaves`.
- **`content/numerical/chapter.tex`**:
  - **Multipoint-Eval**: writes `$A_{mid,r} = (A_{mid,r} \bmod P_{mid,r})$` instead of `$A_{l,r} \bmod P_{mid,r}$`.
  - **Interpolation**: defines 0-indexed $(x_0, y_0), \dots, (x_{n-1}, y_{n-1})$ then sums `$\sum_{i=1}^n$`.
  - **GCD and Resultants**: writes `$\mu_j - \lambda_j$` instead of `$\mu_j - \lambda_i$`, and `$\mathcal{R}(A,B) = a_n^m b_n^m$` instead of `$a_n^m b_m^n$`.
- **`content/number-theory/chapter.tex`**:
  - Bézout's identity writes `For $a \neq $, $b \neq 0$` (missing `0` in `$a \neq 0$`).
  - Typo: `mulitplicative`.
- **Minor typos**:
  - `content/math/chapter.tex`: `quadtratic`, `Esitmates`, `1(MODM)`.
  - `content/graph/chapter.tex`: `recieve`, `feasability`, `For each machines`.
  - `content/graph/Dinic.h`: `Flow algorithm. with complexity`.
  - `content/geometry/lineEquation.h`: `throuhg`.

---

## 5. Repository Hygiene, Naming & Broken Tests

- **Misleading filename**: `content/graph/BiconnectedComponents.h` actually implements `BridgeTree` (2-edge-connected components), not 2-vertex-connected components, while an unused `content/graph/BridgeTree.cpp` (whose multi-edge deduplication is broken) still sits in `content/graph/`.
- **Broken stress test**: `stress-tests/graph/MinimumVertexCover.cpp` (line 4) still includes `../../content/graph/hopcroftKarp.h` (case mismatch after rename to `HopcroftKarp.h`).
- **Committed junk / duplicates / leftovers**:
  - `content/geometry/Voronoi.h~` (editor backup committed to git).
  - `content/numerical/Polynomial-shohag.h` and `content/various/Polynomial-shohag.h` are identical 549-line duplicates (neither imported).
  - Unreferenced headers: `content/data-structures/MoQueriesKACTL.h`, `content/number-theory/Eratosthenes.h`, `content/strings/Hashing-KACTL.h`, `content/data-structures/Matrix.h` (duplicated in `content/numerical/Matrix.h`), and `content/appendix/techniquesMonstars.txt` (commented out in `appendix/chapter.tex`).
  - Untracked build leftovers in root: `header.tmp` and `indent.log`.
  - `content/various/BumpAllocator.h` and `content/various/BumpAllocatorSTL.h` statically allocate `450 << 20` (450 MB), which will MLE on 256 MB memory-limit problems if used verbatim.

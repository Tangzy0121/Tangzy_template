# Tangzy's Algorithm Template Library

Algorithm competition code library — 138 C++ templates across 6 categories, Jiangly-style (struct + template, PascalCase, K&R braces).

## Directory Structure

```
Tangzy_template/
├── 01_Utilities/          # 10 templates — I/O, hashing, utilities
├── 02_Data_Structures/    # 46 templates — Segment Tree, BIT, DSU, Treap, etc.
├── 03_Math/               # 29 templates — Number Theory, NTT, FWT, Simplex, etc.
├── 04_Graph/              # 36 templates — Flow, Matching, SCC, HLD, etc.
├── 05_Strings/            # 10 templates — KMP, Z, AC, SA, SAM, PAM, etc.
├── 06_Geometry/           #  7 templates — Point, Line, Polygon, Convex Hull, etc.
└── README.md
```

## Common Header

All files share this common header (included at top of each `.cpp` file):

```cpp
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using f32 = double;
using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;
using f64 = double;
using f80 = long double;
using f128 = __float128;
using i128 = __int128_t;
using u128 = __uint128_t;

using namespace std;
```

## Template Categories

### 01_Utilities
int128/float128 I/O, fast I/O, safe hash & pb_ds, PBDS ordered set/map, random & debug, binary search, sliding window, discretization, subset enumeration, Cantor expansion, common utilities.

### 02_Data_Structures
DSU (plain/weighted/rollback/persistent), Fenwick Tree (BIT), Segment Tree (standard/dynamic/0-1/persistent/merge-split/Li Chao), Sparse Table (1D/2D), Disjoint Sparse Table, Trie, Monotonic Stack/Queue, Queue with Aggregation, Cartesian Tree, Bitset, Leftist Heap, Sqrt Decomposition, Mo's Algorithm (standard/rollback), CDQ Divide & Conquer, Segment Tree Divide & Conquer, Treap (rotating/FHQ), Splay, Link Cut Tree, Lazy Heap, KD-Tree, Dancing Links (DLX), ODT, Sweep Line (rectangle union).

### 03_Math
Number Theory (sieve, Miller-Rabin, Pollard-Rho), ModInt (Montgomery), Combinatorics, NTT (poly multiply/inv/log/exp/sqrt/pow/div), Matrix, Gaussian Elimination, XOR Basis, Game Theory (SG), FWT, Mobius Inversion, Primitive Root & BSGS, Lucas, CRT/exCRT, Integer Division Block, Catalan, Euclid-like, Adaptive Simpson, Lagrange Interpolation, Stirling Numbers, Min25 Sieve, Simplex, Subset Convolution.

### 04_Graph
Graph class (Dijkstra/SPFA/Johnson), LCA (binary lifting), SCC (Tarjan), EBCC & v-BCC (block-cut tree), 2-SAT, HLD, MaxFlow (Dinic), MinCostMaxFlow, Bounded Flow (upper/lower bounds), Stoer-Wagner (global min cut), Hopcroft-Karp (bipartite matching), KM (weighted bipartite matching), Blossom (general graph matching), Eulerian Graph, Segment Tree Graph, Topological Sort, Kruskal/Prim, Chu-Liu (minimum arborescence), Bipartite Check, Articulation Points, 0-1 BFS, Minimum Cycle, Lexicographically Smallest Shortest Path, Pseudo Forest, Parallel Binary Search, Tree Diameter/Centroid, DSU on Tree, Centroid Decomposition, Virtual Tree, Prufer Sequence, Dominator Tree, Steiner Tree, Bron-Kerbosch (max clique), Tree Hash, Difference Constraints.

### 05_Strings
KMP, Z-Function, Border Tree, Manacher, String Hash, Aho-Corasick, Suffix Array (doubling), Suffix Automaton (SAM), Palindrome Automaton (PAM), Minimal Expression (Duval/Lyndon).

### 06_Geometry
Point2D, Line & Segment, Polygon, Convex Hull (Andrew + Rotating Calipers + Minkowski Sum), Half-Plane Intersection, Circle (intersections + min enclosing circle), Miscellaneous (closest pair, polar sort, segment distance).

## Usage

Each `.cpp` file is self-contained (with the common header). To use a template:

1. Copy the file content
2. Remove the common header if already present in your code
3. Compile with `g++ -std=c++20 -O2`

## Dependencies

Some templates depend on others within the library:
- `BoundedFlow` depends on `MaxFlow` (Dinic)
- `PolyDiv` depends on NTT (`convolution`, `polyInv`)
- `SubsetConvolution` depends on FWT
- `Stirling::s2Row` depends on NTT `convolution`
- Geometry templates depend on `Point2D`

## Source

Extracted from `Algorithm.Tex` — Tangzy's personal LaTeX algorithm template book (91 pages), compiled with XeLaTeX.

## License

Personal use for competitive programming (Codeforces, AtCoder, Luogu, NowCoder, etc.).

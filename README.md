# Algorithm Collection

I collected these C++ implementations while preparing for VOI 2023. The collection ranges from union-find and string matching to persistent data structures and minimum-cost flow. Each link in the index opens the source so you can read the algorithm alongside the contest problem it was written to solve.

## Run an example

The [square-root decomposition example](ChiaCan/main.cpp) replaces values within an inclusive range. To try it, clone the repository and compile this one source file with GNU G++, which provides the `bits/stdc++.h` header used by the contest code.

```sh
git clone https://github.com/nguyentranquangminh/Algorithm-Collection.git
cd Algorithm-Collection
g++ -std=gnu++17 -O2 -DONLINE_JUDGE ChiaCan/main.cpp -o range_replace
./range_replace
```

On Windows with MinGW, use `-o range_replace.exe` and run `.\range_replace.exe` in PowerShell. The `ONLINE_JUDGE` definition makes this example read from the terminal. Without it, the program opens `test.inp` and writes to `test.out` in the working directory.

Enter the array length, the array, and the number of updates. Each update gives the one-based left and right endpoints, the value to find, and its replacement.

```text
5
1 2 1 3 1
2
2 5 1 4
1 3 2 1
```

The first update replaces the ones at positions 3 and 5 with fours. The second replaces the two at position 2 with a one. The program prints the final array.

```text
1 1 4 3 4
```

## Algorithm index

| Topic | Implementations |
| --- | --- |
| Graphs and trees | [2-SAT](2-Sat/main.cpp) · [Bridges](TimCau/main.cpp) · [Articulation points](TimKhop/main.cpp) · [Bridges and articulation points](TimCauVaKhop/main.cpp) · [Bellman–Ford](FordBellman.cpp) · [Lowest common ancestor](LCA/main.cpp) · [Heavy-light decomposition](HeavyLightDecomposition/main.cpp) · [Centroid decomposition](CentroidDecomposition/main.cpp) |
| Flow and matching | [Dinic](DinicFlow/main.cpp) · [Ford–Fulkerson](FordFulkerson/main.cpp) · [Minimum-cost maximum flow](MaxFlowMinCost%28Ford-Bellman%29/main.cpp) · [Bipartite matching](CapGhep/main.cpp) · [Kuhn–Munkres assignment](KuhnMunkres/main.cpp) |
| Connectivity | [Union-find](DisjointSet/main.cpp) · [Rollback union-find](DSU_Rollback/main.cpp) · [Persistent union-find](PersistantDisjointSet/main.cpp) |
| Range queries and updates | [Fenwick tree](FenwickTree/main.cpp) · [Segment tree](SegmentTree%28IT%29/main.cpp) · [Persistent segment tree](PersistentIT/main.cpp) · [One-dimensional RMQ](RMQ/main.cpp) · [Two-dimensional RMQ](RMQ2D/main.cpp) · [Square-root decomposition](ChiaCan/main.cpp) · [Mo’s algorithm](MoAlgo/main.cpp) · [Second Mo implementation](MoAlgo2.0/main.cpp) |
| Strings | [Knuth–Morris–Pratt](KMP.cpp) · [Aho–Corasick](AhoCorasick/main.cpp) · [Suffix array](SuffixArray/main.cpp) · [Standalone hashing source](Hash.cpp) · [Hashing project](Hash/main.cpp) · [Trie](Trie/main.cpp) · [Persistent trie](persistentTRIE/main.cpp) |
| Mathematics, geometry, and dynamic programming | [Chinese remainder theorem](ChineseRemainderTheorem/main.cpp) · [Möbius function](mobiusfunction/main.cpp) · [Euler’s totient function](phifunction/main.cpp) · [Matrix multiplication](NhanMaTran/main.cpp) · [Big-integer arithmetic](XuLiSoLon/main.cpp) · [Convex hull](ConvexHull/main.cpp) · [Convex hull trick](ConvexhullTrick/main.cpp) · [Bitmask dynamic programming](QHDTrangThai%28BitMask%29/main.cpp) |
| Interactive problems | [Binary search with judge feedback](interactive/main.cpp) |

## Using the collection

- **Run a different project.** Open its source from the index and check `main()` and the input-reading code for its input format, test-case loop, and file redirection. Where a folder includes a `.cbp` file, you can also open the project in Code::Blocks.
- **Find a compact implementation.** The [compressed directory](compressed/) collects single-file versions of many algorithms. For the convex hull trick, for example, it includes a [line container](compressed/LineContainer%28ConvexHullTrick%29.cpp).
- **Adapt a solution.** Check array capacities, indexing, and value ranges before reusing it. For example, the range-replacement implementation initializes its block mappings for values from 1 through 100.
- **Try the interactive example.** Its binary search prints and flushes each guess, then reads a reply. Enter `<` when the hidden number is smaller than the guess and `>=` otherwise. Its final line starts with `!`.

## License

Copyright © 2026 Nguyễn Trần Quang Minh. Distributed under the [MIT License](LICENSE).

# Lab 4 — Variant 6
C++17 insertion sort, stable counting sort and directed adjacency-list graph.

## Build and test
From repository root:
```sh
cmake -S lab4 -B lab4/build
cmake --build lab4/build --config Release
ctest --test-dir lab4/build -C Release --output-on-failure
```
Windows application: `.\lab4\build\Release\Lab4App.exe`.
Google Test is fetched during configuration.

## Design decisions
Insertion sort accepts a comparator. Counting sort accepts integral keys, including negative keys, and rejects excessively wide ranges. Non-integral ordered keys use rank compression with std::map before counting; this adds O(n log n) work.
Graph vertices must be orderable and equality comparable. Graph comparison is lexicographic by adjacency lists. Loops are permitted; parallel edges are not. Vertex degree is in-degree plus out-degree. Edge degree counts distinct other edges sharing either endpoint. Confirm this convention with the instructor.
Adjacent vertices are outgoing neighbors. Incident edges include incoming and outgoing edges. Iteration uses read-only snapshots with bidirectional and reverse traversal; obtain a new range after mutation. Iterator removal accepts a vertex or edge snapshot value.
Local assertion-adapter verification: six test cases passed; GCC gcov unique source-line coverage was 100% for both domain headers. Official Google Test and GitHub CI remain unverified. Coverage excludes the interactive CLI. CI threshold is 91%; no tests were deliberately removed to lower coverage.
After approved PR merge, create a tag such as lab4-v1.0.0 to trigger release publication.

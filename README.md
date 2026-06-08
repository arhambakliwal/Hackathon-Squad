# Hackathon Squad — Maximum Weighted Independent Set Solver

A C++ program to find Maximum Weighted Independent Set for a graph.

Given a set of coders with skill ratings and conflict pairs, find a conflict-free team with the highest possible total skill rating.

---

## Problem

Input: N coders with skill ratings, M conflict pairs (edges).  
Goal: Select a subset with maximum total skill rating such that no two selected coders conflict.

This problem is NP-hard in general i.e. there is no polynomial time algorithm to solve this problem and get the exact solution.

The program uses exact algorithms where possible and fast heuristics with local search otherwise.

---

## Approach

### 1. Decompose into Connected Components
The graph is split into connected components via BFS with cycle detection. Each component is solved separately.

### 2. Acyclic Components — Exact DP
If a component is a tree, we can find the exact solution using Dynamic Programming (DP):

1. First we compute the `weight_sum[v]` vector iteratively which contains the value of maximum weight of subtree depending on inclusion of the root v.
   - `weight_sum[v].first` = max weight of subtree rooted at v, with v included
   - `weight_sum[v].second` = max weight of subtree rooted at v, with v excluded

2. Now using these precomputed values we form the set of included vertices accordingly

NOTE: Here we prefer iterative solution to avoid the risk of stack overflow.

### 3. Cyclic Components — Greedy + Local Search
For components with cycles (NP-hard in general):

1. First, sort the vertices by `weight / (degree + 1)` in decreasing order. Then greedily select each vertex if it has no conflicts with already selected vertices.

2. Now we do local search on the obtained set of vertices. Iteratively try replacing each selected vertex with its compatible neighbours if it is profitable. Repeat the process until no improvement.

Local search is skipped for very dense components (`edge_count > 1,000,000`) to stay within the time limit.

---

## Time Complexity

-  BFS for Connected Component detection: O(V+E)
-  Tree Dynamic Programming: O(V) per tree CC
-  Greedy: O(V log V) per cyclic CC
-  Local Search: O(E) per iteration

---

## Build and Run

Requirement: C++17 compiler and `make`.

### Build
```bash
make
```

### Usage
```bash
./main
```

### Remove build artifacts
```bash
make clean
```

---

### Input Format
```
N M
S1 S2 ... SN
u1 v1
u2 v2
...
```
- `N`:  number of coders
- `M`:  number of conflict pairs
- `Si`: skill rating of ith coder
- `ui vi`: conflict between coder ui and coder vi

### Output Format
```
<total skill rating>
<indices of selected coders in ascending order (space-separated)>
```

### Example

Input:
```
5 3
10 20 30 40 50
1 2
2 3
4 5
```

Output:
```
90
1 3 5
```
The conflict pairs are (1,2), (2,3), (4,5). Optimal set of vertices will be {1, 3, 5}, sum of the weights 10+30+50=90.

---

## Project Structure

- `main.cpp`: I/O handling, entry point
- `Graph.h`:  Graph class declaration
- `Graph.cpp`: Graph algorithms implementation

---

## Notes

- Tree components are solved exactly using DP.
- For the cyclic components, the heuristic `weight/(degree+1)` is used, which prioritises vertices with higher weight and fewer conflicts.

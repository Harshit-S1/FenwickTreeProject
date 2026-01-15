# Fenwick Tree (Binary Indexed Tree) – C++

A reusable C++ toolkit implementing multiple **Fenwick Tree (Binary Indexed Tree)** variants with correctness tests and benchmarking.

This project demonstrates efficient prefix and range query techniques commonly used in competitive programming and real-time analytics systems.

---

## Features

### FenwickSum
- Point update: `add(i, delta)`
- Prefix sum: `prefixSum(i)`
- **Range sum query**: `rangeSum(l, r)`
- **Point assignment update**: `setValue(i, x)`

### Range Update + Point Query
Supports:
- Add `val` to all elements in `[l..r]`
- Query single point `i`

Technique: BIT on difference array

### Range Update + Range Query
Supports:
- Add `val` to all elements in `[l..r]`
- Query sum over `[l..r]`

Technique: **Two Fenwick Trees trick**

---

## Time Complexity

| Operation | Complexity |
|----------|------------|
| Point update | `O(log N)` |
| Prefix query | `O(log N)` |
| Range sum query | `O(log N)` |
| Range update | `O(log N)` |

---

## Files

- `main.cpp`  
  Demo program + performance benchmark

- `test_fenwick.cpp`  
  Unit tests using `assert()`

---

## How to Run

### Compile & run demo
```bash
g++ -std=c++17 -O2 main.cpp -o demo
./demo

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

/*
    Project: Fenwick Tree 
    Demonstrates:
      point update + prefix sum
      range sum
      point assignment
      range update + point query
      range update + range query

    Also includes a benchmark: O(N) vs O(log N)
*/

//  FenwickSum 
class FenwickSum {
    int n;
    vector<ll> bit;
    vector<ll> arr; // for set(i,x)

public:
    FenwickSum(int n) : n(n), bit(n + 1, 0), arr(n, 0) {}

    FenwickSum(const vector<ll>& a) : FenwickSum((int)a.size()) {
        for (int i = 0; i < n; i++) {
            add(i, a[i]);
            arr[i] = a[i];
        }
    }

    void add(int idx, ll delta) {
        arr[idx] += delta;
        for (int i = idx + 1; i <= n; i += i & -i)
            bit[i] += delta;
    }

    ll prefixSum(int idx) const {
        ll res = 0;
        for (int i = idx + 1; i > 0; i -= i & -i)
            res += bit[i];
        return res;
    }

    ll rangeSum(int l, int r) const {
        if (l > r) return 0;
        return prefixSum(r) - (l > 0 ? prefixSum(l - 1) : 0);
    }

    void setValue(int idx, ll x) {
        ll delta = x - arr[idx];
        add(idx, delta);
    }

    ll getValue(int idx) const { return arr[idx]; }
};

// RangeUpdatePointQuery 
class RangeUpdatePointQuery {
    int n;
    vector<ll> bit;

    void internalAdd(int idx, ll delta) {
        for (int i = idx + 1; i <= n; i += i & -i)
            bit[i] += delta;
    }

    ll internalSum(int idx) const {
        ll res = 0;
        for (int i = idx + 1; i > 0; i -= i & -i)
            res += bit[i];
        return res;
    }

public:
    RangeUpdatePointQuery(int n) : n(n), bit(n + 1, 0) {}

    void rangeAdd(int l, int r, ll val) {
        internalAdd(l, val);
        if (r + 1 < n) internalAdd(r + 1, -val);
    }

    ll pointQuery(int idx) const {
        return internalSum(idx);
    }
};

// RangeUpdateRangeQuery (2 BIT trick)
class RangeUpdateRangeQuery {
    int n;
    vector<ll> B1, B2;

    void add(vector<ll>& bit, int idx, ll delta) {
        for (int i = idx + 1; i <= n; i += i & -i)
            bit[i] += delta;
    }

    ll sum(const vector<ll>& bit, int idx) const {
        ll res = 0;
        for (int i = idx + 1; i > 0; i -= i & -i)
            res += bit[i];
        return res;
    }

    ll prefixSum(int idx) const {
        if (idx < 0) return 0;
        ll s1 = sum(B1, idx);
        ll s2 = sum(B2, idx);
        return s1 * (idx + 1) - s2;
    }

public:
    RangeUpdateRangeQuery(int n) : n(n), B1(n + 1, 0), B2(n + 1, 0) {}

    void rangeAdd(int l, int r, ll val) {
        add(B1, l, val);
        if (r + 1 < n) add(B1, r + 1, -val);

        add(B2, l, val * l);
        if (r + 1 < n) add(B2, r + 1, -val * (r + 1));
    }

    ll rangeSum(int l, int r) const {
        return prefixSum(r) - prefixSum(l - 1);
    }
};

// DEMO
static void demo() {
    cout << "=== Fenwick Toolkit Demo ===\n\n";

    vector<ll> a = {2, 1, 1, 3, 2, 3, 4};
    FenwickSum ft(a);

    cout << "[FenwickSum]\n";
    cout << "rangeSum(0,3) = " << ft.rangeSum(0, 3) << "\n";
    cout << "rangeSum(2,5) = " << ft.rangeSum(2, 5) << "\n";

    cout << "setValue(3, 10)\n";
    ft.setValue(3, 10);
    cout << "rangeSum(0,3) = " << ft.rangeSum(0, 3) << "\n\n";

    cout << "[RangeUpdatePointQuery]\n";
    RangeUpdatePointQuery rupq(10);
    rupq.rangeAdd(2, 6, 5);
    rupq.rangeAdd(0, 3, 10);
    cout << "pointQuery(2) = " << rupq.pointQuery(2) << "\n";
    cout << "pointQuery(7) = " << rupq.pointQuery(7) << "\n\n";

    cout << "[RangeUpdateRangeQuery]\n";
    RangeUpdateRangeQuery rurq(10);
    rurq.rangeAdd(2, 6, 5);
    rurq.rangeAdd(0, 3, 10);
    cout << "rangeSum(0,6) = " << rurq.rangeSum(0, 6) << "\n";
    cout << "rangeSum(4,6) = " << rurq.rangeSum(4, 6) << "\n\n";
}

// BENCHMARK
static void benchmark() {
    cout << "\n=== Benchmark: O(N) vs O(log N) updates ===\n";

    int n = 100000;
    int updates = 20000;

    vector<ll> normal_prefix(n, 0);
    FenwickSum bit(n);

    auto start_normal = chrono::high_resolution_clock::now();
    for (int k = 0; k < updates; k++) {
        int idx = k % n;
        for (int j = idx; j < n; j++)
            normal_prefix[j] += 1;
    }
    auto end_normal = chrono::high_resolution_clock::now();

    auto start_bit = chrono::high_resolution_clock::now();
    for (int k = 0; k < updates; k++) {
        int idx = k % n;
        bit.add(idx, 1);
    }
    auto end_bit = chrono::high_resolution_clock::now();

    chrono::duration<double> d1 = end_normal - start_normal;
    chrono::duration<double> d2 = end_bit - start_bit;

    cout << "Normal O(N) updates : " << d1.count() << " sec\n";
    cout << "Fenwick O(log N)    : " << d2.count() << " sec\n";
    cout << "Speedup             : " << (d1.count() / d2.count()) << "x\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    demo();
    benchmark();

    cout << "\nDone\n";
    return 0;
}

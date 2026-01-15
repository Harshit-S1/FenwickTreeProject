#include <bits/stdc++.h>
using namespace std;

using ll = long long;

/*
    Unit Tests for Fenwick Tree Toolkit
    Uses assert() for correctness tests
*/

class FenwickSum {
    int n;
    vector<ll> bit;
    vector<ll> arr;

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

// TESTS
static void test_A_and_B() {
    vector<ll> a = {2, 1, 1, 3, 2, 3, 4};
    FenwickSum ft(a);

    assert(ft.rangeSum(0, 3) == 7);
    assert(ft.rangeSum(2, 5) == 9);

    ft.setValue(3, 10); // change 3 -> 10
    assert(ft.getValue(3) == 10);
    assert(ft.rangeSum(0, 3) == 14);
}

static void test_C1() {
    int n = 10;
    RangeUpdatePointQuery ds(n);

    ds.rangeAdd(2, 6, 5);
    ds.rangeAdd(0, 3, 10);

    assert(ds.pointQuery(0) == 10);
    assert(ds.pointQuery(2) == 15);
    assert(ds.pointQuery(4) == 5);
    assert(ds.pointQuery(7) == 0);
}

static void test_C2() {
    int n = 10;
    RangeUpdateRangeQuery ds(n);

    ds.rangeAdd(2, 6, 5);
    ds.rangeAdd(0, 3, 10);

    assert(ds.rangeSum(0, 6) == 65);
    assert(ds.rangeSum(2, 3) == 30);
    assert(ds.rangeSum(4, 6) == 15);
    assert(ds.rangeSum(7, 9) == 0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    test_A_and_B();
    test_C1();
    test_C2();

    cout << "All tests passed\n";
    return 0;
}

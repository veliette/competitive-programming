/*
    Fenwick Tree (Binary Indexed Tree)

    Operations:
    - update(i, delta): Adds delta to position i.
    - set(i, value): Replaces the value at position i.
    - query(i): Returns the prefix sum [1, i].
    - rangeSum(l, r): Returns the range sum [l, r].

    Complexity:
    - update: O(log n)
    - set: O(log n)
    - query: O(log n)
    - rangeSum: O(log n)
    - Space: O(n)

    Indexing: 1-based.
*/

#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<long long> bit;

    Fenwick(int size) {
        n = size;
        bit.assign(n + 1, 0); 
    }

    void update(int i, long long delta) {
        while (i <= n) {
            bit[i] += delta;
            i += i & -i;
        }
    }

    void set(int i, long long value) {
        long long delta = value - query(i) + query(i - 1);
        update(i, delta);
    }

    long long query(int i) {
        long long sum = 0;

        while (i > 0) {
            sum += bit[i];
            i -= i & -i;
        }

        return sum;
    }

    long long rangeSum(int l, int r) {
        return query(r) - query(l - 1);
    }
};


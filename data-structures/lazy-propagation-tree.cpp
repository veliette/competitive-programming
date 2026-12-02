/*

  Lazy Segment Tree
 
  Time Complexity:
  - Build: O(n)
  - Range update (range addition): O(log n)
  - Range sum query: O(log n)
 
  Space Complexity: O(n)
 
  Optimization:
  Uses Lazy Propagation to defer updates to child nodes
  until they are needed. This avoids updating every element
  individually, reducing range updates from O(n) to O(log n).
  
 */

#include <bits/stdc++.h>
using namespace std;

struct SegmentTree {
    int n;
    vector<long long> tree;
    vector<long long> lazy;

    SegmentTree(int size) {
        n = size;

        tree.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
    }

    void build(const vector<long long>& a, int node, int l, int r) {
        if (l == r) {
            tree[node] = a[l];
            return;
        }

        int mid = l + (r - l) / 2;

        int left = 2 * node;
        build(a, left, l, mid);

        int right = 2 * node + 1;
        build(a, right, mid + 1, r);

        tree[node] = tree[left] + tree[right];
    }

    void apply(int node, int L, int R, long long delta) {
        lazy[node] += delta;
        tree[node] += (R - L + 1) * delta;
    }

    void push(int node, int L, int R) {
        long long val = lazy[node];

        if (val == 0 || L == R)
            return;

        int mid = L + (R - L) / 2;

        apply(2 * node, L, mid, val);
        apply(2 * node + 1, mid + 1, R, val);

        lazy[node] = 0;
    }

    void update(int node, int L, int R, int l, int r, long long delta) {
        if (r < L || R < l)
            return;

        if (l <= L && R <= r) {
            apply(node, L, R, delta);
            return;
        }

        push(node, L, R);

        int mid = L + (R - L) / 2;

        int left = 2 * node;
        update(left, L, mid, l, r, delta);

        int right = 2 * node + 1;
        update(right, mid + 1, R, l, r, delta);

        tree[node] = tree[left] + tree[right];
    }

    long long query(int node, int L, int R, int l, int r) {
        if (r < L || R < l)
            return 0;

        if (l <= L && R <= r)
            return tree[node];

        push(node, L, R);

        int mid = L + (R - L) / 2;

        long long left = query(2 * node, L, mid, l, r);
        long long right = query(2 * node + 1, mid + 1, R, l, r);

        return left + right;
    }
};

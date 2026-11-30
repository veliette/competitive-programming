/*

  Segment Tree - Range Minimum Query
 
  Complexity:
  - Build:  O(n)
  - Query:  O(log n)
  - Update: O(log n)
  - Space:  O(n)
 
  Optimization:
  - Uses a vector of size 4*n to safely store the tree.
  - Uses recursive interval splitting.
  - Passes the input array by const reference to avoid copying.
  - Recomputes only the affected nodes after an update.
  
 */


#include <bits/stdc++.h>
using namespace std;

struct SegmentTree {
    int n;
    vector<int> tree;

    SegmentTree(int size) {
        n = size;
        tree.assign(4 * n, 0);
    }

    void build(const vector<int>& a, int node, int l, int r) {
        if (l == r) {
            tree[node] = a[l];
            return;
        }

        int mid = l + (r-l) / 2;

        int left = node * 2;
        build(a, left, l, mid);

        int right = node * 2 + 1;
        build(a, right, mid + 1, r);

        tree[node] = min(tree[left], tree[right]);
    }

    int query(int node, int L, int R, int l, int r) {
        if (r < L || R < l)
            return INT_MAX;
        if (l <= L && R <= r)
            return tree[node];

        int mid = L + (R-L) / 2;

        int left = query(2 * node, L, mid, l, r);
        int right = query(2 * node + 1, mid + 1, R, l, r);

        return min(left, right);
    }

    void update(int node, int L, int R, int pos, int val) {
        if (L == R) {
            tree[node] = val;
            return;
        }

        int mid = L + (R-L) / 2;

        if (pos <= mid) {
            update(2 * node, L, mid, pos, val);
        } else {
            update(2 * node + 1, mid + 1, R, pos, val);
        }

        tree[node] = min(tree[2 * node], tree[2 * node + 1]);
    }
};

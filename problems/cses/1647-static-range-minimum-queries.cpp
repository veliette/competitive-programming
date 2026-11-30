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

        int left = 2 * node;
        build(a, left, l, mid);

        int right = 2 * node + 1;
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
};

int main() {
	int n, q;
    cin >> n >> q;

    SegmentTree st(n);
    vector<int> a(n+1);

    for (int i = 1; i <= n; i++) {
        int num;
        cin >> num;

        a[i] = num;
    }

    st.build(a, 1, 1, n);

    while (q--) {
        int l, r;
        cin >> l >> r;

        cout << st.query(1, 1, n, l, r) << '\n';
    }

    return 0;
}

// Disjoint Set Union (DSU)
// Optimizations:
// - Path Compression
// - Union by Size
// Time Complexity: O(alpha(n)) amortized per operation

#include <bits/stdc++.h>
using namespace std;

int find(vector<int>& parent, int x);
void unite(vector<int>& parent, vector<int>& size, int x, int y);
bool same(vector<int>& parent, int x, int y);

int main() {
	int n, m;
    cin >> n >> m;

    vector<int> parent(n, -1);
    vector<int> size(n, 1);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;

        if (find(parent, u) != find(parent, v))
            unite(parent, size, u, v);
    }

    int q;
    cin >> q;

    for (int i = 0; i < q; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;

        cout << ( same(parent, u, v) ? "YES" : "NO" ) << '\n';
    }

    return 0;
}

int find(vector<int>& parent, int x) {
    if (parent[x] == -1)
        return x;

    parent[x] = find(parent, parent[x]);

    return parent[x];
}

void unite(vector<int>& parent, vector<int>& size, int x, int y) {
    int a = find(parent, x);
    int b = find(parent, y);

    if (a == b) return;

    if (size[a] > size[b]) {
        parent[b] = a;
        size[a] += size[b];
    } else {
        parent[a] = b;
        size[b] += size[a];
    }
}

bool same(vector<int>& parent, int x, int y) {
    return find(parent, x) == find(parent, y);
}

#include <bits/stdc++.h>
using namespace std;

int find(vector<int>& parent, int x);
bool unite(vector<int>& parent, vector<int>& sz, int x, int y);

int main() {
	int n, m;
    cin >> n >> m;

    vector<int> parent(n, -1);
    vector<int> sz(n, 1);

    int components = n;
    int maxNumComp = 1;

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;

        if (unite(parent, sz, u, v)) {
            components--;
            maxNumComp = max(maxNumComp, sz[find(parent, u)]);
        }

        cout << components << ' ' << maxNumComp << '\n';
    }
}

int find(vector<int>& parent, int x) {
    if (parent[x] == -1)
        return x;

    parent[x] = find(parent, parent[x]);

    return parent[x];
}

bool unite(vector<int>& parent, vector<int>& sz, int x, int y) {
    int a = find(parent, x);
    int b = find(parent, y);

    if (a == b) 
        return false;

    if (sz[a] > sz[b]) {
        parent[b] = a;
        sz[a] += sz[b];
    } else {
        parent[a] = b;
        sz[b] += sz[a];
    }

    return true;
}

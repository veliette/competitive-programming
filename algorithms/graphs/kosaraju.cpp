#include <bits/stdc++.h>
using namespace std;

void dfs1(const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& orden, int u);
void dfs2(const vector<vector<int>>& adjTrans, vector<bool>& visited, vector<int>& componente, int u);

int main() {
	int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);
    vector<vector<int>> adjTrans(n);
    vector<bool> visited(n, false);
    vector<int> orden;
    vector<vector<int>> scc;

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adjTrans[v].push_back(u);
    }

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfs1(adj, visited, orden, i);
        }
    }

    fill(visited.begin(), visited.end(), false);

    for (int i = orden.size()-1; i >= 0; i--) {
        if (!visited[orden[i]]) {
            scc.push_back({});
            dfs2(adjTrans, visited, scc.back(), orden[i]);
        }
    }

    cout << "Numero de SCCs: " << scc.size() << "\n\n";

    for (int i = 0; i < (int)scc.size(); i++) {
        cout << "SCC " << i << ":";
        for (int u : scc[i])
            cout << ' ' << u;
        cout << '\n';
    }

    return 0;
}

void dfs1(const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& orden, int u) {
    visited[u] = true;

    for (int v : adj[u]) {
        if (!visited[v])
            dfs1(adj, visited, orden, v);
    }

    orden.push_back(u);
}

void dfs2(const vector<vector<int>>& adjTrans, vector<bool>& visited, vector<int>& componente, int u) {
    visited[u] = true;
    componente.push_back(u);

    for (int v : adjTrans[u]) {
        if (!visited[v])
            dfs2(adjTrans, visited, componente, v);
    }
}

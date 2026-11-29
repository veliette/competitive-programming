#include <bits/stdc++.h>
using namespace std;

void dfs(const vector<vector<int>>& adj, vector<bool>& visited, stack<int>& s, vector<bool>& inStack, 
    vector<int>& tin, vector<int>& low, int& scc, int& t, int u);

int main() {
	int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);
    vector<bool> visited(n, false);
    stack<int> s;
    vector<bool> inStack(n, false);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
    }

    int scc = 0;
    int t = 0;
    vector<int> tin(n);
    vector<int> low(n);

    for (int u = 0; u < n; u++) {
        if (!visited[u])
            dfs(adj, visited, s, inStack, tin, low, scc, t, u);
    }

    return 0;
}

void dfs(const vector<vector<int>>& adj, vector<bool>& visited, stack<int>& s, vector<bool>& inStack, 
    vector<int>& tin, vector<int>& low, int& scc, int& t, int u) {
    
    tin[u] = t;
    low[u] = t;
    t++;

    visited[u] = true;
    s.push(u);
    inStack[u] = true;

    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(adj, visited, s, inStack, tin, low, scc, t, v);
            low[u] = min(low[u], low[v]);
        } else if (inStack[v]) {
            low[u] = min(low[u], tin[v]);
        }
    }

    if (tin[u] == low[u]) {
        scc++;
        cout << "SCC " << scc << ": ";

        while (true) {
            int v = s.top();
            s.pop();
            inStack[v] = false;

            cout << v << ' ';

            if (u == v)
                break;
        }

        cout << '\n';
    }
}

#include <bits/stdc++.h>
using namespace std;

void dfs1(const vector<vector<int>>& adj, vector<bool>& visited, stack<int>& s, vector<bool>& inStack, 
    const vector<long long>& coins, vector<long long>& condensed, vector<int>& component, vector<int>& tin, 
    vector<int>& low, int& scc, int& t, int u);

void dfs2(const vector<vector<int>>& dag, vector<bool>& dagVisited, vector<long long>& condensed, 
    long long& ans, int u);

int main() {
	int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);
    vector<bool> visited(n, false);
    vector<long long> coins(n);
    vector<long long> condensed;
    vector<int> component(n);

    for (int i = 0; i < n; i++) {
        int c;
        cin >> c;

        coins[i] = c;
    }

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;

        adj[u].push_back(v);
    }

    stack<int> s;
    vector<bool> inStack(n, false);
    vector<int> tin(n);
    vector<int> low(n);

    int scc = 0;
    int t = 0;

    for (int u = 0; u < n; u++) {
        if (!visited[u]) {
            dfs1(adj, visited, s, inStack, coins, condensed, component, tin, low, scc, t, u);
        }
    }

    vector<vector<int>> dag(scc);
    vector<bool> dagVisited(scc, false);

    for (int u = 0; u < n; u++) {
        for (int v : adj[u]) {
            if (component[u] != component[v])
                dag[component[u]].push_back(component[v]);
        }
    }

    long long ans = 0;

    for (int u = 0; u < scc; u++) {
        if (!dagVisited[u]) {
            dfs2(dag, dagVisited, condensed, ans, u);
        }
    }

    cout << ans;

    return 0;
}

void dfs1(const vector<vector<int>>& adj, vector<bool>& visited, stack<int>& s, vector<bool>& inStack, 
    const vector<long long>& coins, vector<long long>& condensed, vector<int>& component, vector<int>& tin, 
    vector<int>& low, int& scc, int& t, int u) {
    
    tin[u] = t;
    low[u] = t;
    t++;

    visited[u] = true;
    s.push(u);
    inStack[u] = true;

    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs1(adj, visited, s, inStack, coins, condensed, component, tin, low, scc, t, v);
            low[u] = min(low[u], low[v]);
        } else if (inStack[v]) {
            low[u] = min(low[u], tin[v]);
        }
    }

    if (tin[u] == low[u]) {
        condensed.push_back(0);
        while (true) {
            int v = s.top();
            s.pop();
            inStack[v] = false;

            condensed[scc] += coins[v];
            component[v] = scc;

            if (u == v)
                break;
        }
        scc++;
    }
}

void dfs2(const vector<vector<int>>& dag, vector<bool>& dagVisited, vector<long long>& condensed, 
    long long& ans, int u) {
    
    dagVisited[u] = true;

    long long mayor = 0;

    for (int v : dag[u]) {
        if (!dagVisited[v])
            dfs2(dag, dagVisited, condensed, ans, v);

        mayor = max(mayor, condensed[v]);
    }

    condensed[u] += mayor;
    ans = max(ans, condensed[u]);
}

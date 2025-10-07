#include<bits/stdc++.h>
using namespace std;

class LCACalculator {
    const int M = 20;
    vector<vector<int>> adj, Par;
    vector<int> dep;

public:
    LCACalculator(int n, const vector<vector<int>>& adjacencyList) {
        adj = adjacencyList;
        dep.resize(n + 1, 0);
        Par.assign(n + 1, vector<int>(M, 0));
    }

    void preprocess(int root = 1) {
        dfs(root, 0);
    }

    int getDistance(int u, int v) {
        return dep[u] + dep[v] - 2 * dep[LCA(u, v)];
    }

private:
    void dfs(int cur, int par) {
        dep[cur] = dep[par] + 1;
        Par[cur][0] = par;
        for (int j = 1; j < M; j++) {
            Par[cur][j] = Par[Par[cur][j - 1]][j - 1];
        }
        for (int x : adj[cur]) {
            if (x != par) dfs(x, cur);
        }
    }

    int LCA(int u, int v) {
        if (u == v) return u;
        if (dep[u] < dep[v]) swap(u, v);
        int diff = dep[u] - dep[v];
        for (int j = M - 1; j >= 0; j--) {
            if ((diff >> j) & 1) u = Par[u][j];
        }
        for (int j = M - 1; j >= 0; j--) {
            if (Par[u][j] != Par[v][j]) {
                u = Par[u][j];
                v = Par[v][j];
            }
        }
        return (u != v ? Par[u][0] : u);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    cin >> n >> q;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    LCACalculator lca(n, adj);
    lca.preprocess();

    while (q--) {
        int u, v;
        cin >> u >> v;
        cout << lca.getDistance(u, v) << "\n";
    }

    return 0;
}

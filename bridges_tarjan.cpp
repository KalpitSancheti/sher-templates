
#include <bits/stdc++.h>
using namespace std;

void findBridges(int u, int parent, vector<int> &disc, vector<int> &low, vector<vector<int>> &adj, vector<pair<int, int>> &bridges, int &timer) {
    disc[u] = low[u] = timer++;
    
    for (int v : adj[u]) {
        if (v == parent) continue; // Skip the parent edge
        
        if (disc[v] == -1) { // If v is not visited
            findBridges(v, u, disc, low, adj, bridges, timer);
            
            low[u] = min(low[u], low[v]);
            
            // Bridge condition
            if (low[v] > disc[u]) {
                bridges.push_back({u, v});
            }
        } else { 
            // Update low value of u for back edge
            low[u] = min(low[u], disc[v]);
        }
    }
}

void tarjanBridge(int n, vector<vector<int>> &adj) {
    vector<int> disc(n, -1), low(n, -1);
    vector<pair<int, int>> bridges;
    int timer = 0;
    
    for (int i = 0; i < n; i++) {
        if (disc[i] == -1) {
            findBridges(i, -1, disc, low, adj, bridges, timer);
        }
    }
    
    cout << "Bridges in the graph:\n";
    for (auto &bridge : bridges) {
        cout << bridge.first << " -- " << bridge.second << "\n";
    }
}

int main() {
    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> adj(n);
    
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    tarjanBridge(n, adj);
    
    return 0;
}

// Example Input:
// 5 5
// 0 1
// 0 2
// 1 2
// 1 3
// 3 4

// Example Output:
// Bridges in the graph:
// 3 -- 4
// 1 -- 3

// Let me know if you want me to add anything or optimize the code further! 🚀

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Structure to represent an edge in the graph.
struct Edge {
    int u, v, weight;
};

// Disjoint Set Union (Union-Find) for cycle detection.
class DSU {
public:
    vector<int> parent, rank;

    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        // Initially, each node is its own parent.
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }
    
    // Find the representative of the set with path compression.
    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }
    
    // Union two sets by rank.
    bool unionSets(int x, int y) {
        int xRoot = find(x);
        int yRoot = find(y);
        if (xRoot == yRoot)
            return false;
        if (rank[xRoot] < rank[yRoot])
            swap(xRoot, yRoot);
        parent[yRoot] = xRoot;
        if (rank[xRoot] == rank[yRoot])
            rank[xRoot]++;
        return true;
    }
};

int main() {
    int n, m;
    // n: number of vertices (0-indexed), m: number of edges
    cout << "Enter number of vertices and edges: ";
    cin >> n >> m;
    
    vector<Edge> edges(m);
    cout << "Enter each edge in the format: u v weight\n";
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;
    }
    
    // Sort edges in increasing order of weight.
    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
        return a.weight < b.weight;
    });
    
    DSU dsu(n);
    int mst_weight = 0;
    vector<Edge> mst_edges;
    
    // Process each edge in order.
    for (const auto &edge : edges) {
        // If including this edge doesn't form a cycle, include it in the MST.
        if (dsu.unionSets(edge.u, edge.v)) {
            mst_weight += edge.weight;
            mst_edges.push_back(edge);
        }
    }
    
    // Output the total weight of the MST and the edges included.
    cout << "\nTotal weight of MST: " << mst_weight << "\n";
    cout << "Edges in the MST:\n";
    for (const auto &edge : mst_edges) {
        cout << edge.u << " -- " << edge.v << " == " << edge.weight << "\n";
    }
    
    return 0;
}

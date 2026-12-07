// ============================================================
// Lab 10 - Task 2
// Breadth First Search (BFS)
// Graph is stored as an adjacency list (undirected).
// A queue is used to visit vertices level by level.
// ============================================================

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
private:
    int V;                          // number of vertices
    vector<vector<int> > adj;       // adjacency list

    void bfsFrom(int s, vector<bool> &visited) const {
        queue<int> q;
        visited[s] = true;
        q.push(s);

        while (!q.empty()) {
            int v = q.front();
            q.pop();
            cout << v << " ";
            for (size_t i = 0; i < adj[v].size(); i++) {
                int next = adj[v][i];
                if (!visited[next]) {
                    visited[next] = true;   // mark when enqueued
                    q.push(next);
                }
            }
        }
    }

public:
    Graph(int vertices) : V(vertices), adj(vertices) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);        // undirected graph
    }

    void BFS(int start) const {
        vector<bool> visited(V, false);
        cout << "BFS traversal: ";
        bfsFrom(start, visited);
        for (int i = 0; i < V; i++)           // remaining components
            if (!visited[i])
                bfsFrom(i, visited);
        cout << endl;
    }

    void display() const {
        cout << "Adjacency list:\n";
        for (int i = 0; i < V; i++) {
            cout << i << " -> ";
            for (size_t j = 0; j < adj[i].size(); j++)
                cout << adj[i][j] << " ";
            cout << endl;
        }
    }
};

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;
    cout << "Enter number of edges: ";
    cin >> E;

    Graph g(V);
    cout << "Enter each edge as two vertices (0 to " << V - 1 << "):\n";
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        if (u < 0 || v < 0 || u >= V || v >= V) {
            cout << "Invalid edge, try again.\n";
            i--;
            continue;
        }
        g.addEdge(u, v);
    }

    int start;
    cout << "Enter starting vertex: ";
    cin >> start;
    if (start < 0 || start >= V) {
        cout << "Invalid starting vertex.\n";
        return 1;
    }

    cout << endl;
    g.display();
    cout << endl;
    g.BFS(start);
    return 0;
}

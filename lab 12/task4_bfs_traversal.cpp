#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class GraphBFS {
private:
    static const int V = 6;
    char labels[V] = {'A', 'B', 'C', 'D', 'E', 'F'};
    vector<int> adj[V];

public:
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void displayAdjacencyList() {
        cout << "----- Adjacency List -----" << endl;
        for (int i = 0; i < V; i++) {
            cout << labels[i] << " (" << i << "): ";
            for (int neighbor : adj[i]) {
                cout << labels[neighbor] << " ";
            }
            cout << endl;
        }
    }

    void BFS(int start) {
        bool visited[V] = {false};
        int level[V] = {0};
        queue<int> q;

        visited[start] = true;
        level[start] = 0;
        q.push(start);

        cout << "\nBFS Traversal starting from " << labels[start] << " (" << start << "): ";
        while (!q.empty()) {
            int vertex = q.front();
            q.pop();

            cout << labels[vertex] << "(" << vertex << ") ";

            for (int next : adj[vertex]) {
                if (!visited[next]) {
                    visited[next] = true;
                    level[next] = level[vertex] + 1;
                    q.push(next);
                }
            }
        }
        cout << endl;

        cout << "\n----- Distance (Levels) from " << labels[start] << " -----" << endl;
        for (int i = 0; i < V; i++) {
            cout << "Vertex " << labels[i] << " (" << i << ") -> Level " << level[i] << endl;
        }
    }
};

int main() {
    GraphBFS g;

    cout << "===== GRAPH CREATION FOR BFS =====" << endl;
    g.addEdge(0, 1); // A - B
    g.addEdge(0, 2); // A - C
    g.addEdge(1, 3); // B - D
    g.addEdge(1, 4); // B - E
    g.addEdge(2, 5); // C - F

    g.displayAdjacencyList();

    cout << "\n===== BREADTH FIRST SEARCH (BFS) =====" << endl;
    g.BFS(0);

    return 0;
}

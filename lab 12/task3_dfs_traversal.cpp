#include <iostream>
#include <vector>
using namespace std;

class GraphDFS {
private:
    static const int V = 6;
    char labels[V] = {'A', 'B', 'C', 'D', 'E', 'F'};
    vector<int> adj[V];

    void dfsHelper(int vertex, bool visited[]) {
        visited[vertex] = true;
        cout << labels[vertex] << "(" << vertex << ") ";

        for (int next : adj[vertex]) {
            if (!visited[next]) {
                dfsHelper(next, visited);
            }
        }
    }

public:
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void displayAdjacencyList() {
        cout << "----- Adjacency List Representation -----" << endl;
        for (int i = 0; i < V; i++) {
            cout << labels[i] << " (" << i << ") -> ";
            for (int neighbor : adj[i]) {
                cout << labels[neighbor] << "(" << neighbor << ") -> ";
            }
            cout << "NULL" << endl;
        }
    }

    void startDFS(int start) {
        bool visited[V] = {false};
        cout << "\nDFS Traversal starting from " << labels[start] << " (" << start << "): ";
        dfsHelper(start, visited);
        cout << endl;
    }
};

int main() {
    GraphDFS g;

    cout << "===== GRAPH CREATION FOR DFS =====" << endl;
    g.addEdge(0, 1); // A - B
    g.addEdge(0, 2); // A - C
    g.addEdge(1, 3); // B - D
    g.addEdge(1, 4); // B - E
    g.addEdge(2, 5); // C - F

    g.displayAdjacencyList();

    cout << "\n===== DEPTH FIRST SEARCH (DFS) =====" << endl;
    g.startDFS(0);
    g.startDFS(1);

    return 0;
}

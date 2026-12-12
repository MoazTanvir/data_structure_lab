#include <iostream>
#include <iomanip>
using namespace std;

class AdjacencyMatrixGraph {
private:
    static const int V = 5;
    char vertices[V] = {'A', 'B', 'C', 'D', 'E'};
    int adjMatrix[V][V];

public:
    AdjacencyMatrixGraph() {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                adjMatrix[i][j] = 0;
            }
        }
    }

    void addEdge(int u, int v) {
        adjMatrix[u][v] = 1;
        adjMatrix[v][u] = 1;
        cout << "Connected vertex " << vertices[u] << " and vertex " << vertices[v] << endl;
    }

    void removeEdge(int u, int v) {
        adjMatrix[u][v] = 0;
        adjMatrix[v][u] = 0;
        cout << "Removed connection between " << vertices[u] << " and " << vertices[v] << endl;
    }

    bool hasEdge(int u, int v) {
        return adjMatrix[u][v] == 1;
    }

    void displayMatrix() {
        cout << "\n----- Adjacency Matrix -----" << endl;
        cout << "    ";
        for (int i = 0; i < V; i++) {
            cout << vertices[i] << "  ";
        }
        cout << endl;

        for (int i = 0; i < V; i++) {
            cout << " " << vertices[i] << "  ";
            for (int j = 0; j < V; j++) {
                cout << adjMatrix[i][j] << "  ";
            }
            cout << endl;
        }
    }

    void displayDegrees() {
        cout << "\n----- Vertex Degrees -----" << endl;
        for (int i = 0; i < V; i++) {
            int deg = 0;
            for (int j = 0; j < V; j++) {
                deg += adjMatrix[i][j];
            }
            cout << "Vertex " << vertices[i] << " degree: " << deg << endl;
        }
    }
};

int main() {
    AdjacencyMatrixGraph g;

    cout << "===== BUILDING GRAPH (ADJACENCY MATRIX) =====" << endl;
    g.addEdge(0, 1); // A - B
    g.addEdge(0, 2); // A - C
    g.addEdge(1, 3); // B - D
    g.addEdge(2, 3); // C - D
    g.addEdge(3, 4); // D - E

    g.displayMatrix();
    g.displayDegrees();

    cout << "\n===== EDGE VERIFICATION & REMOVAL =====" << endl;
    cout << "Is A connected to C? " << (g.hasEdge(0, 2) ? "Yes" : "No") << endl;
    cout << "Is A connected to E? " << (g.hasEdge(0, 4) ? "Yes" : "No") << endl;

    g.removeEdge(2, 3); // Remove C - D
    g.displayMatrix();

    return 0;
}

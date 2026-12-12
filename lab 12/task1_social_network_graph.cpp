#include <iostream>
#include <string>
using namespace std;

class Graph {
private:
    string users[6] = {"Ali", "Ahmed", "Sara", "Bilal", "Usman", "Ayesha"};
    int edges[10][2];
    int edgeCount = 0;

public:
    void addConnection(int user1, int user2) {
        if (edgeCount < 10) {
            edges[edgeCount][0] = user1;
            edges[edgeCount][1] = user2;
            edgeCount++;
            cout << "Added friendship: " << users[user1] << " -- " << users[user2] << endl;
        }
    }

    void displayUsers() {
        cout << "\n----- All Registered Users -----" << endl;
        for (int i = 0; i < 6; i++) {
            cout << "Vertex " << i << ": " << users[i] << endl;
        }
    }

    void displayGraph() {
        cout << "\n----- User Friendships (Undirected Edges) -----" << endl;
        for (int i = 0; i < edgeCount; i++) {
            cout << users[edges[i][0]] << " <--> " << users[edges[i][1]] << endl;
        }
        cout << "Total Vertices: 6 | Total Edges: " << edgeCount << endl;
    }

    void showFriendsOf(int userIndex) {
        cout << "\nFriends of " << users[userIndex] << ": ";
        bool found = false;
        for (int i = 0; i < edgeCount; i++) {
            if (edges[i][0] == userIndex) {
                cout << users[edges[i][1]] << " ";
                found = true;
            } else if (edges[i][1] == userIndex) {
                cout << users[edges[i][0]] << " ";
                found = true;
            }
        }
        if (!found) cout << "None";
        cout << endl;
    }
};

int main() {
    Graph socialNet;

    cout << "===== SOCIAL NETWORK GRAPH INITIALIZATION =====" << endl;
    socialNet.addConnection(0, 1); // Ali - Ahmed
    socialNet.addConnection(0, 2); // Ali - Sara
    socialNet.addConnection(1, 3); // Ahmed - Bilal
    socialNet.addConnection(2, 4); // Sara - Usman
    socialNet.addConnection(3, 5); // Bilal - Ayesha
    socialNet.addConnection(1, 4); // Ahmed - Usman

    socialNet.displayUsers();
    socialNet.displayGraph();

    cout << "\n===== CONNECTION LOOKUP =====" << endl;
    socialNet.showFriendsOf(0);
    socialNet.showFriendsOf(1);

    return 0;
}

#include <iostream>
#include <queue>
using namespace std;

#define MAX 20
#define INF 9999

class Graph {
    int n;
    int a[MAX][MAX];
    string city[MAX];

public:

    Graph(int x) {
        n = x;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                a[i][j] = 0;
            }
        }

        for (int i = 0; i < n; i++) {
            cout << "Enter location " << i << ": ";
            cin >> city[i];
        }
    }

    void addRoad() {
        int u, v, w;

        cout << "Enter first location number: ";
        cin >> u;

        cout << "Enter second location number: ";
        cin >> v;

        cout << "Enter road distance: ";
        cin >> w;

        if (u < 0 || u >= n || v < 0 || v >= n ||
            u == v || w <= 0) {
            cout << "Invalid road details!\n";
            return;
        }

        a[u][v] = w;
        a[v][u] = w;

        cout << "Road added successfully!\n";
    }

    void displayGraph() {
        cout << "\nRoad Network:\n";

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cout << a[i][j] << "\t";
            }
            cout << endl;
        }
    }

    void BFS(int start) {
        if (start < 0 || start >= n) {
            cout << "Invalid location!\n";
            return;
        }

        int visited[MAX] = {0};
        queue<int> q;

        visited[start] = 1;
        q.push(start);

        cout << "\nBFS Traversal: ";

        while (!q.empty()) {
            int v = q.front();
            q.pop();

            cout << city[v] << " ";

            for (int i = 0; i < n; i++) {
                if (a[v][i] != 0 && !visited[i]) {
                    visited[i] = 1;
                    q.push(i);
                }
            }
        }

        cout << endl;
    }

    void DFSUtil(int v, int visited[]) {
        visited[v] = 1;
        cout << city[v] << " ";

        for (int i = 0; i < n; i++) {
            if (a[v][i] != 0 && !visited[i]) {
                DFSUtil(i, visited);
            }
        }
    }

    void DFS(int start) {
        if (start < 0 || start >= n) {
            cout << "Invalid location!\n";
            return;
        }

        int visited[MAX] = {0};

        cout << "\nDFS Traversal: ";
        DFSUtil(start, visited);
        cout << endl;
    }

    void dijkstra(int start) {
        if (start < 0 || start >= n) {
            cout << "Invalid location!\n";
            return;
        }

        int dist[MAX], visited[MAX] = {0};
        int parent[MAX];

        for (int i = 0; i < n; i++) {
            dist[i] = INF;
            parent[i] = -1;
        }

        dist[start] = 0;

        for (int i = 0; i < n; i++) {
            int u = -1;

            for (int j = 0; j < n; j++) {
                if (!visited[j] &&
                    (u == -1 || dist[j] < dist[u])) {
                    u = j;
                }
            }

            if (u == -1 || dist[u] == INF)
                break;

            visited[u] = 1;

            for (int v = 0; v < n; v++) {
                if (a[u][v] != 0 && !visited[v] &&
                    dist[u] + a[u][v] < dist[v]) {

                    dist[v] = dist[u] + a[u][v];
                    parent[v] = u;
                }
            }
        }

        cout << "\nShortest Distances from " << city[start] << ":\n";

        for (int i = 0; i < n; i++) {
            cout << city[i] << " : ";

            if (dist[i] == INF) {
                cout << "Not reachable\n";
            } else {
                cout << dist[i] << endl;
            }
        }

        int end;
        cout << "\nEnter destination location number: ";
        cin >> end;

        if (end < 0 || end >= n) {
            cout << "Invalid destination!\n";
            return;
        }

        if (dist[end] == INF) {
            cout << "No path available!\n";
            return;
        }

        int path[MAX], count = 0;
        int temp = end;

        while (temp != -1) {
            path[count++] = temp;
            temp = parent[temp];
        }

        cout << "Shortest Path: ";

        for (int i = count - 1; i >= 0; i--) {
            cout << city[path[i]];

            if (i != 0)
                cout << " -> ";
        }

        cout << "\nTotal Distance: " << dist[end] << endl;
    }

    void prim() {
        int key[MAX], parent[MAX];
        int visited[MAX] = {0};
        int total = 0;

        for (int i = 0; i < n; i++) {
            key[i] = INF;
            parent[i] = -1;
        }

        key[0] = 0;

        for (int i = 0; i < n; i++) {
            int u = -1;

            for (int j = 0; j < n; j++) {
                if (!visited[j] &&
                    (u == -1 || key[j] < key[u])) {
                    u = j;
                }
            }

            if (u == -1 || key[u] == INF) {
                cout << "Graph is disconnected!\n";
                return;
            }

            visited[u] = 1;

            for (int v = 0; v < n; v++) {
                if (a[u][v] != 0 && !visited[v] &&
                    a[u][v] < key[v]) {

                    key[v] = a[u][v];
                    parent[v] = u;
                }
            }
        }

        cout << "\nMinimum Spanning Tree:\n";

        for (int i = 1; i < n; i++) {
            cout << city[parent[i]] << " - "
                 << city[i] << " : " << key[i] << endl;

            total += key[i];
        }

        cout << "Total Minimum Cost: " << total << endl;
    }
};

int main() {
    int n, choice, start;

    cout << "Enter number of locations: ";
    cin >> n;

    if (n <= 0 || n > MAX) {
        cout << "Invalid number of locations!\n";
        return 0;
    }

    Graph g(n);

    do {
        cout << "\n===== SMART CITY ROAD NAVIGATION SYSTEM =====\n";
        cout << "1. Add Road\n";
        cout << "2. Display Road Network\n";
        cout << "3. BFS Traversal\n";
        cout << "4. DFS Traversal\n";
        cout << "5. Dijkstra Shortest Path\n";
        cout << "6. Prim Minimum Spanning Tree\n";
        cout << "7. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            g.addRoad();
            break;

        case 2:
            g.displayGraph();
            break;

        case 3:
            cout << "Enter starting location number: ";
            cin >> start;
            g.BFS(start);
            break;

        case 4:
            cout << "Enter starting location number: ";
            cin >> start;
            g.DFS(start);
            break;

        case 5:
            cout << "Enter starting location number: ";
            cin >> start;
            g.dijkstra(start);
            break;

        case 6:
            g.prim();
            break;

        case 7:
            cout << "Thank you!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 7);

    return 0;
}

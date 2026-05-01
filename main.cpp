// Akashdeep Singh || Lab 34 || Comsc-210
// This program models a computer network as a graph and applies DFS, BFS, Dijkstra's algorithm, and prim's MST to simulate routing, analyze connectivity, and compute optimal network paths
#include <iostream>
#include <vector>
#include <list>
#include <queue>
#include <limits>
using namespace std;

// Function prototypes
void add_edge(vector<list<pair<int,int>>>& graph, int u, int v, int w);
void print_graph(const vector<list<pair<int,int>>>& graph);
void dfs(const vector<list<pair<int,int>>>& graph, int start);
void dfs_helper(const vector<list<pair<int,int>>>& graph, int v, vector<bool>& visited);
void bfs(const vector<list<pair<int,int>>>& graph, int start);

// Step 3
void dfs_network_trace(const vector<list<pair<int,int>>>& graph, int start);
void bfs_layer_routing(const vector<list<pair<int,int>>>& graph, int start);

//Step 4
void dijkstra(const vector<list<pair<int,int>>>& graph, int start);

// ===== Step 5 prototype (Prim's MST) =====
void prim(const vector<list<pair<int,int>>>& graph);

//Step 6 Menu System
void menu(vector<list<pair<int,int>>>& graph);

int main() {
    //Step 2
    const int N = 9;
    vector<list<pair<int,int>>> graph(N);

    add_edge(graph, 0, 1, 8);
    add_edge(graph, 0, 2, 21);
    add_edge(graph, 1, 2, 6);
    add_edge(graph, 1, 3, 5);
    add_edge(graph, 1, 4, 4);
    add_edge(graph, 2, 7, 11);
    add_edge(graph, 2, 8, 8);
    add_edge(graph, 3, 4, 9);
    add_edge(graph, 5, 6, 10);
    add_edge(graph, 5, 7, 15);
    add_edge(graph, 5, 8, 5);
    add_edge(graph, 6, 7, 3);
    add_edge(graph, 6, 8, 7);
    //End Step 2

    cout << "Graph's adjacency list:\n";
    print_graph(graph);

    cout << "DFS starting from vertex 0:\n";
    dfs(graph, 0);

    cout << "\nBFS starting from vertex 0:\n";
    bfs(graph, 0);

    cout << "\n\nDFS Network Trace (Packet Routing Simulation):\n";
    dfs_network_trace(graph, 0);   // <-- Step 3 DFS wrapper call

    cout << "\n\nBFS Layer Routing (Shortest hops first):\n";
    bfs_layer_routing(graph, 0);   // <-- Step 3 BFS wrapper call
    
    cout << "\n\nShortest Paths (Dijkstra):\n"; // <-- Step 4 
    dijkstra(graph, 0);

    //Step 6 (replaces ALL previous step 1-5 calls with this:)
    menu(graph);

    return 0;
}

// Add undirected edge
void add_edge(vector<list<pair<int,int>>>& graph, int u, int v, int w) {
    graph[u].push_back({v, w});
    graph[v].push_back({u, w});
}

void print_graph(const vector<list<pair<int,int>>>& graph) {
    cout << "Computer Network Topology:\n";
    cout << "==========================\n";
    for (int i = 0; i < graph.size(); i++) {
        cout << "Router " << i << " connects to:\n";
        for (auto edge : graph[i]) {
            cout << "  -> Router " << edge.first
                 << " (Latency: " << edge.second << " ms)\n";
        }
    }
}

// DFS
void dfs(const vector<list<pair<int,int>>>& graph, int start) {
    vector<bool> visited(graph.size(), false);
    dfs_helper(graph, start, visited);
}

void dfs_helper(const vector<list<pair<int,int>>>& graph, int v, vector<bool>& visited) {
    visited[v] = true;
    cout << v << " ";

    for (auto edge : graph[v]) {
        if (!visited[edge.first]) {
            dfs_helper(graph, edge.first, visited);
        }
    }
}

// BFS
void bfs(const vector<list<pair<int,int>>>& graph, int start) {
    vector<bool> visited(graph.size(), false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        cout << v << " ";

        for (auto edge : graph[v]) {
            if (!visited[edge.first]) {
                visited[edge.first] = true;
                q.push(edge.first);
            }
        }
    }
}

// ======================= STEP 3 FUNCTIONS ===========================
void dfs_network_trace(const vector<list<pair<int,int>>>& graph, int start) {
    vector<bool> visited(graph.size(), false);

    cout << "Purpose: Tracing possible packet propagation paths through the network\n";
    cout << "=====================================================================\n";

    vector<int> stack;
    stack.push_back(start);

    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();

        if (!visited[v]) {
            visited[v] = true;

            cout << "Inspecting Router " << v << "...\n";

            for (auto edge : graph[v]) {
                int neighbor = edge.first;
                int latency = edge.second;

                if (!visited[neighbor]) {
                    cout << "  → Possible route to Router " << neighbor
                         << " (Latency: " << latency << " ms)\n";
                    stack.push_back(neighbor);
                }
            }
        }
    }
}
//Step 3 narative BFS function
void bfs_layer_routing(const vector<list<pair<int,int>>>& graph, int start) {
    vector<bool> visited(graph.size(), false);
    queue<int> q;

    cout << "Purpose: Analyzing hop-by-hop routing layers from the source router\n";
    cout << "====================================================================\n";

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        cout << "Checking Router " << v << "...\n";

        for (auto edge : graph[v]) {
            int neighbor = edge.first;
            int latency = edge.second;

            if (!visited[neighbor]) {
                visited[neighbor] = true;
                cout << "  → Next reachable router: Router " << neighbor
                     << " (Latency: " << latency << " ms)\n";
                q.push(neighbor);
            }
        }
    }
}

// ======================= STEP 4: Dijkstra ===========================
void dijkstra(const vector<list<pair<int,int>>>& graph, int start) {
    int n = graph.size();
    vector<int> dist(n, INT_MAX);
    dist[start] = 0;

    vector<bool> visited(n, false);

    for (int i = 0; i < n; i++) {
        int u = -1;

        for (int j = 0; j < n; j++) {
            if (!visited[j] && (u == -1 || dist[j] < dist[u])) {
                u = j;
            }
        }

        visited[u] = true;

        for (auto edge : graph[u]) {
            int v = edge.first;
            int w = edge.second;

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    cout << "Shortest path from node " << start << ":\n";
    for (int i = 0; i < n; i++) {
        cout << start << " -> " << i << " : " << dist[i] << endl;
    }
}

// ======================= STEP 5: Prim's MST =========================
void prim(const vector<list<pair<int,int>>>& graph) {
    int n = graph.size();
    vector<int> key(n, INT_MAX);
    vector<bool> inMST(n, false);
    vector<int> parent(n, -1);

    key[0] = 0;

    for (int i = 0; i < n - 1; i++) {
        int u = -1;

        for (int j = 0; j < n; j++) {
            if (!inMST[j] && (u == -1 || key[j] < key[u])) {
                u = j;
            }
        }

        inMST[u] = true;

        for (auto edge : graph[u]) {
            int v = edge.first;
            int w = edge.second;

            if (!inMST[v] && w < key[v]) {
                key[v] = w;
                parent[v] = u;
            }
        }
    }

    cout << "Minimum Spanning Tree edges:\n";
    for (int i = 1; i < n; i++) {
        cout << "Edge from " << parent[i]
             << " to " << i
             << " with weight: " << key[i] << endl;
    }
}

// ======================= STEP 6: Menu ===============================
void menu(vector<list<pair<int,int>>>& graph) {
    int choice;

    do {
        cout << "\nNetwork Menu:\n";
        cout << "[1] Display network\n";
        cout << "[2] BFS traversal\n";
        cout << "[3] DFS traversal\n";
        cout << "[4] Shortest paths\n";
        cout << "[5] Minimum Spanning Tree\n";
        cout << "[0] Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                print_graph(graph);
                break;
            case 2:
                bfs(graph, 0);
                cout << endl;
                break;
            case 3:
                dfs(graph, 0);
                cout << endl;
                break;
            case 4:
                dijkstra(graph, 0);
                break;
            case 5:
                prim(graph);
                break;
        }

    } while (choice != 0);
}

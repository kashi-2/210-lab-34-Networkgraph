// Graph.cpp
#include <iostream>
#include <vector>
#include <list>
#include <queue>
using namespace std;

// Function prototypes
void add_edge(vector<list<pair<int,int>>>& graph, int u, int v, int w);
void print_graph(const vector<list<pair<int,int>>>& graph);
void dfs(const vector<list<pair<int,int>>>& graph, int start);
void dfs_helper(const vector<list<pair<int,int>>>& graph, int v, vector<bool>& visited);
void bfs(const vector<list<pair<int,int>>>& graph, int start);

int main() {
    const int N = 7;
    vector<list<pair<int,int>>> graph(N);

    add_edge(graph, 0, 1, 12);
    add_edge(graph, 0, 2, 8);
    add_edge(graph, 0, 3, 21);
    add_edge(graph, 2, 3, 6);
    add_edge(graph, 2, 6, 2);
    add_edge(graph, 2, 4, 4);
    add_edge(graph, 2, 5, 5);
    add_edge(graph, 4, 5, 9);
    add_edge(graph, 5, 6, 6);

    cout << "Graph's adjacency list:\n";
    print_graph(graph);

    cout << "DFS starting from vertex 0:\n";
    dfs(graph, 0);

    cout << "\nBFS starting from vertex 0:\n";
    bfs(graph, 0);

    return 0;
}

// Add undirected edge
void add_edge(vector<list<pair<int,int>>>& graph, int u, int v, int w) {
    graph[u].push_back({v, w});
    graph[v].push_back({u, w});
}

void print_graph(const vector<list<pair<int,int>>>& graph) {
    for (int i = 0; i < graph.size(); i++) {
        cout << i << " --> ";
        for (auto edge : graph[i]) {
            cout << "(" << edge.first << ", " << edge.second << ") ";
        }
        cout << endl;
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
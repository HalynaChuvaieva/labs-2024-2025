#include <iostream>
using namespace std;
const int MAX_N = 10000;

struct Edge {
    int to;
    Edge* next;
};

Edge* graph[MAX_N];
bool visited[MAX_N];
int maxDist = 0;
int farthestNode = 0;

void addEdge(int u, int v) {
    Edge* e1 = new Edge{ v, graph[u] };
    graph[u] = e1;

    Edge* e2 = new Edge{ u, graph[v] };
    graph[v] = e2;
}

void dfs(int node, int dist) {
    visited[node] = true;
    if (dist > maxDist) {
        maxDist = dist;
        farthestNode = node;
    }

    for (Edge* e = graph[node]; e != nullptr; e = e->next) {
        if (!visited[e->to]) {
            dfs(e->to, dist + 1);
        }
    }
}

int main() {
    int n;
    cout << "Введіть кількість вершин дерева: ";
    cin >> n;
    cout << "Введіть " << n - 1 << " ребер\n";
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
    }

    for (int i = 0; i < n; i++) visited[i] = false;
    maxDist = 0;
    dfs(0, 0);

    for (int i = 0; i < n; i++) visited[i] = false;
    maxDist = 0;
    dfs(farthestNode, 0);

    cout << "Діаметр дерева: " << maxDist << "\n";

    return 0;
}
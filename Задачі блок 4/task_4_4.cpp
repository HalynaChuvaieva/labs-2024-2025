#include <iostream>

using namespace std;

const int INF = 1e9;
const int MAX_N = 1000;

struct Edge {
    int to;
    int weight;
    Edge* next;
};

struct Node {
    Edge* head;
    int dist;
    bool visited;
};

Node graph[MAX_N];
int n, m; 

void addEdge(int u, int v, int w) {
    Edge* e1 = new Edge{ v, w, graph[u].head };
    graph[u].head = e1;

    Edge* e2 = new Edge{ u, w, graph[v].head }; 
    graph[v].head = e2;
}

int nodewithmindist() {
    int minDist = INF;
    int minIndex = -1;
    for (int i = 0; i < n; i++) {
        if (!graph[i].visited && graph[i].dist < minDist) {
            minDist = graph[i].dist;
            minIndex = i;
        }
    }
    return minIndex;
}

bool algorithmD(int A, int B, int X) {
    for (int i = 0; i < n; i++) {
        graph[i].dist = INF;
        graph[i].visited = false;
    }

    graph[A].dist = 0;

    for (int i = 0; i < n; i++) {
        int u = nodewithmindist();
        if (u == -1) break;

        graph[u].visited = true;

        for (Edge* e = graph[u].head; e != nullptr; e = e->next) {
            int v = e->to;
            int w = e->weight;
            if (!graph[v].visited && graph[u].dist + w < graph[v].dist) {
                graph[v].dist = graph[u].dist + w;
            }
        }
    }

    return graph[B].dist <= X;
}

int main() {
    cout << "Введіть кількість пристроїв та кабелів: ";
    cin >> n >> m;

    for (int i = 0; i < n; i++) {
        graph[i].head = nullptr;
    }

    cout << "Введіть " << m << " з'єднань\n";
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        addEdge(u, v, w);
    }

    int A, B, X;
    cout << "Введіть пристрій A, пристрій B і заряд батареї X: ";
    cin >> A >> B >> X;

    if (algorithmD(A, B, X)) {
        cout << "Mожна дістатись\n";
    }
    else {
        cout << "Не можна дістатись\n";
    }

    return 0;
}


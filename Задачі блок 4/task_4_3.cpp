#include <iostream>
using namespace std;
const int MAX_N = 1000;

struct Node {
    int degree;
    bool visited;
};

struct Edge {
    int to;
    Edge* next;
};

Node nodes[MAX_N];
Edge* graph[MAX_N];
int n, m;

void addEdge(int a, int b) {
    Edge* e1 = new Edge{ b, graph[a] };
    graph[a] = e1;
    nodes[a].degree++;

    Edge* e2 = new Edge{ a, graph[b] };
    graph[b] = e2;
    nodes[b].degree++;
}

void dfs(int v) {
    nodes[v].visited = true;
    for (Edge* e = graph[v]; e != nullptr; e = e->next) {
        if (!nodes[e->to].visited) {
            dfs(e->to);
        }
    }
}

int main() {
    cout << "Введіть кількість перехресть і доріг: ";
    cin >> n >> m;

    for (int i = 0; i < n; i++) {
        graph[i] = nullptr;
        nodes[i].degree = 0;
        nodes[i].visited = false;
    }

    cout << "Введіть пари перехресть для кожної дороги:\n";
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
    }

    int start = -1;
    for (int i = 0; i < n; i++) {
        if (nodes[i].degree > 0) {
            start = i;
            break;
        }
    }

    if (start == -1) {
        cout << "Немає жодної дороги.\n";
        return 0;
    }

    dfs(start);

    for (int i = 0; i < n; i++) {
        if (nodes[i].degree > 0 && !nodes[i].visited) {
            cout << "Граф не зв’язний\n";
            return 0;
        }
    }

    int odd_count = 0;
    for (int i = 0; i < n; i++) {
        if (nodes[i].degree % 2 == 1) {
            odd_count++;
        }
    }

    if (odd_count == 2) {
        cout << "Iснує шлях\n";
    }
    else {
        cout << "Не існує шлях\n";
    }

    return 0;
}


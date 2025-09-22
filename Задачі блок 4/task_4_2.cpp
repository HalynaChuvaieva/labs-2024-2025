#include <iostream> 
using namespace std;
const int MAX_N = 1000; 

struct Edge {
    int to;          
    Edge* next; 
};

struct Node {
    int in_degree;
    Edge* head;
};

Node graph[MAX_N];
int queue[MAX_N];
int n, m; 

void addEdge(int from, int to) {
    Edge* edge = new Edge;     
    edge->to = to;             
    edge->next = graph[from].head; 
    graph[from].head = edge;
    graph[to].in_degree++;      
}

bool hasCycle() {
    int front = 0, rear = 0;
    for (int i = 0; i < n; i++) {
        if (graph[i].in_degree == 0) {
            queue[rear++] = i;
        }
    }
    int visited = 0; 
    while (front < rear) {
        int u = queue[front++];
        visited++;           
        for (Edge* e = graph[u].head; e != nullptr; e = e->next) {
            int v = e->to;          
            graph[v].in_degree--; 
            if (graph[v].in_degree == 0) {
                queue[rear++] = v;
            }
        }
    }
    return visited < n;
}

int main() {
    setlocale(LC_CTYPE, "ukr");
    cout << "Введіть кількість блоків та кількість залежностей: ";
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        graph[i].head = nullptr;
        graph[i].in_degree = 0;
    }
    cout << "Введіть залежності a → b):\n";
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
    }
    if (hasCycle()) {
        cout << "Цикл існує\n";
    }
    else {
        cout << "Циклів немає\n";
    }

    return 0;
}

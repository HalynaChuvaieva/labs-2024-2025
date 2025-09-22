#include <iostream>
using namespace std;

struct QueueNode {
    int value;
    QueueNode* next;
};

struct Queue {
    QueueNode* front;
    QueueNode* rear;

    void init() {
        front = rear = NULL;
    }

    bool isEmpty() {
        return front == NULL;
    }

    void enqueue(int value) {
        QueueNode* newNode = new QueueNode;
        newNode->value = value;
        newNode->next = NULL;

        if (rear == NULL) {
            front = rear = newNode;
        }
        else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    int dequeue() {
        if (isEmpty()) return -1;

        int val = front->value;
        QueueNode* temp = front;
        front = front->next;
        if (front == NULL) rear = NULL;

        delete temp;
        return val;
    }

    void clear() {
        while (!isEmpty()) {
            dequeue();
        }
    }
};

bool bfs(int** graph, int n, int start, int end) {
    bool* visited = new bool[n];
    int* parent = new int[n];

    for (int i = 0; i < n; i++) {
        visited[i] = false;
        parent[i] = -1;
    }

    Queue q;
    q.init();
    q.enqueue(start);
    visited[start] = true;

    bool found = false;

    while (!q.isEmpty()) {
        int current = q.dequeue();

        if (current == end) {
            found = true;
            break;
        }

        for (int i = 0; i < n; i++) {
            if (graph[current][i] && !visited[i]) {
                visited[i] = true;
                parent[i] = current;
                q.enqueue(i);
            }
        }
    }

    if (found) {
        cout << "Маршрут існує: ";
        int path[100];
        int len = 0;
        int node = end;

        while (node != -1) {
            path[len++] = node;
            node = parent[node];
        }

        for (int i = len - 1; i >= 0; i--) {
            cout << path[i];
            if (i > 0) cout << " -> ";
        }
        cout << endl;
    }
    else {
        cout << "Маршрут не існує." << endl;
    }

    delete[] visited;
    delete[] parent;
    q.clear();

    return found;
}

int main(){
    int n = 6;
    int** graph = new int* [n];

    for (int i = 0; i < n; i++) {
        graph[i] = new int[n];
        for (int j = 0; j < n; j++) {
            graph[i][j] = 0;
        }
    }
    graph[0][1] = graph[1][0] = 1;
    graph[0][2] = graph[2][0] = 1;
    graph[1][3] = graph[3][1] = 1;
    graph[2][4] = graph[4][2] = 1;
    graph[4][5] = graph[5][4] = 1;

    int start = 0, end = 5;

    bfs(graph, n, start, end);

    for (int i = 0; i < n; i++)
        delete[] graph[i];
    delete[] graph;

    return 0;
}

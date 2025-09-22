#include <iostream>    
#define MAXN 1005  
#define INF 1000000000 
using namespace std;

struct Edge {
    int to;
    int weight;
};

struct HeapNode {
    int vertex;
    int dist;
};

Edge graph[MAXN][MAXN];  
int deg[MAXN];           
int dist[MAXN];          
int parent[MAXN];      
bool visited[MAXN];      

HeapNode heap[MAXN * MAXN];  
int heapSize = 0;

void swap(HeapNode& a, HeapNode& b) {
    HeapNode temp = a;
    a = b;
    b = temp;
}

void siftUp(int i) {
    while (i > 0 && heap[(i - 1) / 2].dist > heap[i].dist) {
        swap(heap[i], heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void insertinHeap(int v, int d) {
    heap[heapSize].vertex = v;
    heap[heapSize].dist = d;
    siftUp(heapSize);
    heapSize++;
}

void siftDown(int i) {
    int minIndex = i;
    int l = 2 * i + 1;
    if (l < heapSize && heap[l].dist < heap[minIndex].dist)
        minIndex = l;
    int r = 2 * i + 2;
    if (r < heapSize && heap[r].dist < heap[minIndex].dist)
        minIndex = r;
    if (i != minIndex) {
        swap(heap[i], heap[minIndex]);
        siftDown(minIndex);
    }
}

HeapNode pullMin() {
    HeapNode result = heap[0];
    heap[0] = heap[--heapSize];
    siftDown(0);
    return result;
}

void dijkstra(int n, int start) {
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }
    dist[start] = 0;
    insertinHeap(start, 0);
    while (heapSize > 0) {
        HeapNode node = pullMin();
        int u = node.vertex;
        if (visited[u])
            continue;
        visited[u] = true;
        for (int i = 0; i < deg[u]; i++) {
            int v = graph[u][i].to;
            int w = graph[u][i].weight;

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                insertinHeap(v, dist[v]);
            }
        }
    }
}

void printPath(int v) {
    if (parent[v] == -1) {
        cout << "No path";
        return;
    }

    if (parent[v] != -1)
        printPath(parent[v]);

    cout << v << " ";
}

int main() {
    int n, m, s;
    cin >> n >> m >> s; 

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w; 
        graph[u][deg[u]].to = v;
        graph[u][deg[u]++].weight = w;
    }

    dijkstra(n, s);

    for (int i = 0; i < n; i++) {
        if (dist[i] == INF) {
            cout << "Вершина " << i << ": недосяжна\n";
        }
        else {
            cout << "Вершина " << i << ": відстань = " << dist[i] << ", шлях = ";
            printPath(i);
            cout << endl;
        }
    }

    return 0;
}


#include <iostream>
using namespace std;
const int MAX_N = 100;
const int MAX_M = 100;
struct Map {
    int grid[MAX_N][MAX_M];
    bool visited[MAX_N][MAX_M];
    int n, m;
};
void dfs(Map& map, int n, int m) {
    if (n < 0 || m < 0 || n >= map.n || m >= map.m) return;
    if (map.visited[n][m] || map.grid[n][m] == 0) return;
    map.visited[n][m] = true;
    dfs(map, n + 1, m);
    dfs(map, n - 1, m);
    dfs(map, n, m + 1);
    dfs(map, n, m - 1);
}
int count(Map& map) {
    int count = 0;
    for (int i = 0; i < map.n; ++i) {
        for (int j = 0; j < map.m; ++j) {
            if (!map.visited[i][j] && map.grid[i][j] == 1) {
                dfs(map, i, j);
                count++;
            }
        }
    }
    return count;
}

int main() {
    Map map;
    cin >> map.n >> map.m;
    for (int i = 0; i < map.n; ++i) {
        for (int j = 0; j < map.m; ++j) {
            cin >> map.grid[i][j];
            map.visited[i][j] = false;
        }
    }
    cout << "Number of islands: " << count(map) << endl;


    return 0;
}

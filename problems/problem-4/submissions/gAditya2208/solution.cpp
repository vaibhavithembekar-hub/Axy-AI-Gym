#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int rows, cols;
    cin >> rows >> cols;

    vector<vector<int>> grid(rows, vector<int>(cols));
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            cin >> grid[i][j];

    if (rows <= 2 || cols <= 2) { cout << 0 << '\n'; return 0; }

    // Min-heap BFS from boundary
    // (height, row, col)
    priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<>> pq;
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));

    for (int i = 0; i < rows; i++) {
        pq.push({grid[i][0], i, 0});          visited[i][0] = true;
        pq.push({grid[i][cols-1], i, cols-1}); visited[i][cols-1] = true;
    }
    for (int j = 1; j < cols - 1; j++) {
        pq.push({grid[0][j], 0, j});            visited[0][j] = true;
        pq.push({grid[rows-1][j], rows-1, j});  visited[rows-1][j] = true;
    }

    const int dx[] = {0, 0, 1, -1};
    const int dy[] = {1, -1, 0, 0};
    long long water = 0;

    while (!pq.empty()) {
        auto [h, r, c] = pq.top(); pq.pop();
        for (int d = 0; d < 4; d++) {
            int nr = r + dx[d], nc = c + dy[d];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || visited[nr][nc]) continue;
            visited[nr][nc] = true;
            if (grid[nr][nc] < h) {
                water += h - grid[nr][nc];
                pq.push({h, nr, nc});
            } else {
                pq.push({grid[nr][nc], nr, nc});
            }
        }
    }

    cout << water << '\n';
    return 0;
}

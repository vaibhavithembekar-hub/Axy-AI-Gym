#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    vector<vector<int>> dist(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> dist[i][j];

    if (n == 1) { cout << 0 << '\n'; return 0; }
    if (n == 2) { cout << dist[0][1] + dist[1][0] << '\n'; return 0; }

    const int INF = 1e9;

    if (n <= 20) {
        // Held-Karp exact TSP: O(2^n * n^2)
        int sz = 1 << n;
        vector<vector<int>> dp(sz, vector<int>(n, INF));
        dp[1][0] = 0;

        for (int mask = 1; mask < sz; mask++) {
            if (!(mask & 1)) continue;
            for (int last = 0; last < n; last++) {
                if (!(mask & (1 << last))) continue;
                if (dp[mask][last] == INF) continue;
                for (int nxt = 0; nxt < n; nxt++) {
                    if (mask & (1 << nxt)) continue;
                    int nmask = mask | (1 << nxt);
                    int nc = dp[mask][last] + dist[last][nxt];
                    if (nc < dp[nmask][nxt]) dp[nmask][nxt] = nc;
                }
            }
        }

        int full = sz - 1;
        int ans = INF;
        for (int i = 1; i < n; i++)
            if (dp[full][i] != INF)
                ans = min(ans, dp[full][i] + dist[i][0]);
        cout << ans << '\n';
    } else {
        // Nearest neighbor from every start + 2-opt
        auto route_cost = [&](const vector<int>& r) {
            int c = 0;
            for (int i = 0; i < n; i++) c += dist[r[i]][r[(i + 1) % n]];
            return c;
        };

        auto nearest_neighbor = [&](int start) {
            vector<bool> vis(n, false);
            vector<int> r = {start};
            vis[start] = true;
            for (int step = 1; step < n; step++) {
                int cur = r.back(), best_j = -1, best_d = INF;
                for (int j = 0; j < n; j++)
                    if (!vis[j] && dist[cur][j] < best_d) { best_d = dist[cur][j]; best_j = j; }
                r.push_back(best_j);
                vis[best_j] = true;
            }
            return r;
        };

        auto two_opt = [&](vector<int>& r) {
            bool improved = true;
            while (improved) {
                improved = false;
                for (int i = 0; i < n - 1; i++) {
                    for (int j = i + 2; j < n; j++) {
                        if (i == 0 && j == n - 1) continue;
                        int ni = i + 1, nj = (j + 1) % n;
                        int delta = dist[r[i]][r[ni]] + dist[r[j]][r[nj]]
                                  - dist[r[i]][r[j]] - dist[r[ni]][r[nj]];
                        if (delta > 0) {
                            reverse(r.begin() + i + 1, r.begin() + j + 1);
                            improved = true;
                        }
                    }
                }
            }
        };

        int best = INF;
        int tries = min(n, 20);
        for (int s = 0; s < tries; s++) {
            auto r = nearest_neighbor(s);
            two_opt(r);
            best = min(best, route_cost(r));
        }
        cout << best << '\n';
    }

    return 0;
}

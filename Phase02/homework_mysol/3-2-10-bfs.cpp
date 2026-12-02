#include <algorithm>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

int main() {

    const int dx[] = {-1, 0, 1, 0};
    const int dy[] = {0, -1, 0, 1};

    int k;
    cin >> k;
    while (k--) {
        int m, n;
        cin >> m >> n;

        vector<vector<int>> h(m + 1, vector<int>(n + 1));
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                cin >> h[i][j];
            }
        }

        int x0, y0, p;
        cin >> x0 >> y0 >> p;

        vector<pair<int, int>> sources(p);
        for (auto& [x, y] : sources) {
            cin >> x >> y;
        }

        sort(sources.begin(), sources.end(), [&h](const auto& a, const auto& b) {
            return h[a.first][a.second] > h[b.first][b.second];
        });

        vector<vector<bool>> soaked(m + 1, vector<bool>(n + 1, false));
        for (auto [sx, sy] : sources) {
            if (soaked[sx][sy]) continue;

            const int level = h[sx][sy];
            queue<pair<int, int>> q;
            soaked[sx][sy] = true;
            q.push({sx, sy});

            while (!q.empty() && !soaked[x0][y0]) {
                auto [x, y] = q.front();
                q.pop();

                for (int d = 0; d < 4; ++d) {
                    int nx = x + dx[d];
                    int ny = y + dy[d];

                    if (nx < 1 || nx > m || ny < 1 || ny > n) continue;
                    if (soaked[nx][ny] || h[nx][ny] > level) continue;

                    soaked[nx][ny] = true;  // 发现时就标记
                    q.push({nx, ny});
                }
            }

            if (soaked[x0][y0]) break;
        }

        cout << (soaked[x0][y0] ? "Yes" : "No") << '\n';
    }
}
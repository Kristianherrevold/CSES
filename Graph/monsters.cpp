#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<int> vi;
typedef pair<int, int> pii;

int main() {
    int r, c;
    cin >> r >> c;
    vector<string> grid(r);
    for (auto& r : grid) {
        cin >> r;
    }

    queue<pii> q;
    vector<vi> first_visitor(r, vi(c, -1));
    pii player;
    vector<pii> doors;
    vector<vector<pii>> parents(r, vector<pii>(c, {-1, -1}));

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (grid[i][j] == 'A') {
                first_visitor[i][j] = 0;
                player = {i, j};
                parents[i][j] = {i, j};
            } else if (grid[i][j] == 'M') {
                first_visitor[i][j] = 1;
                q.push({i, j});
                parents[i][j] = {i, j};
            }

            if ((i == 0 || i == r - 1 || j == 0 || j == c - 1) &&
                grid[i][j] != '#') {
                doors.push_back({i, j});
            }
        }
    }
    q.push(player);

    vector<pii> dir = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    while (!q.empty()) {
        auto [cur_x, cur_y] = q.front();
        q.pop();
        int color = first_visitor[cur_x][cur_y];

        for (auto [dx, dy] : dir) {
            int nx = cur_x + dx;
            int ny = cur_y + dy;

            if (nx < 0 || nx >= r || ny < 0 || ny >= c) continue;
            if (first_visitor[nx][ny] != -1 || grid[nx][ny] == '#') continue;
            q.push({nx, ny});
            parents[nx][ny] = {cur_x, cur_y};
            first_visitor[nx][ny] = color;
        }
    }

    for (auto [door_x, door_y] : doors) {
        if (first_visitor[door_x][door_y] == 0) {
            cout << "YES\n";
            string path;
            int x = door_x;
            int y = door_y;

            while (pii{x, y} != player) {
                auto [px, py] = parents[x][y];
                if (x > px) path.push_back('D');
                else if (x < px) path.push_back('U');
                else if (y > py) path.push_back('R');
                else path.push_back('L');

                x = px;
                y = py;
            }
            reverse(path.begin(), path.end());
            cout << path.size() << '\n';
            for (auto c : path) {
                cout << c;
            }
            cout << '\n';
            return 0;
        }
    }

    cout << "NO\n";
    return 0;
}

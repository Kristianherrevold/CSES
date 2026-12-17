#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<int> vi;
typedef pair<int, int> pii;

int main() {
  int n, m;
  cin >> n >> m;
  vector<vi> adj(n);
  vi parents(n, -1);
  vector<pii> roads(m);
  vi depth(n, 0);
  for (int i = 0; i < m; i++) {
    int a, b;
    cin >> a >> b;
    a--;
    b--;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }

  queue<int> q;
  for (int i = 0; i < n; i++) {
    if (parents[i] != -1)
      continue;

    q.push(i);
    parents[i] = i;

    while (!q.empty()) {
      int cur = q.front();
      q.pop();

      for (auto &nx : adj[cur]) {
        if (nx == parents[cur])
          continue;
        if (parents[nx] == -1) {
          parents[nx] = cur;
          depth[nx] = depth[cur] + 1;
          q.push(nx);
        }

        else {
          vi left = {cur};
          vi right = {nx};
          int a = cur;
          int b = nx;

          while (depth[a] > depth[b]) {
            left.push_back(parents[a]);
            a = parents[a];
          }

          while (depth[b] > depth[a]) {
            right.push_back(parents[b]);
            b = parents[b];
          }

          while (a != b) {
            left.push_back(parents[a]);
            right.push_back(parents[b]);
            a = parents[a];
            b = parents[b];
          }

          right.pop_back();
          reverse(right.begin(), right.end());
          left.insert(left.end(), right.begin(), right.end());
          left.push_back(cur);

          cout << size(left) << '\n';
          for (auto &i : left) {
            cout << i + 1 << ' ';
          }
          return 0;
        }
      }
    }
  }
  cout << "IMPOSSIBLE\n";
  return 0;
}

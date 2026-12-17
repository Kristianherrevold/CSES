#include <iostream>
#include <vector>
using namespace std;

bool dfs(const vector<vector<int>> &adj, vector<int> &place, int u) {
  for (int v : adj[u]) {
    if (place[v] == 0) {
      place[v] = 3 - place[u];
      if (!dfs(adj, place, v)) {
        return false;
      }
    } else if (place[v] == place[u]) {
      return false;
    }
  }
  return true;
}

int main() {
  int n, m;
  cin >> n >> m;
  vector<vector<int>> adj(n + 1);
  vector<int> place(n + 1, 0);

  for (int i = 0; i < m; i++) {
    int a, b;
    cin >> a >> b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }

  for (int u = 1; u <= n; u++) {
    if (place[u] == 0) {
      place[u] = 1;
      if (!dfs(adj, place, u)) {
        cout << "IMPOSSIBLE\n";
        return 0;
      }
    }
  }

  for (int u = 1; u <= n; u++) {
    cout << place[u] << ' ';
  }
  cout << '\n';
}

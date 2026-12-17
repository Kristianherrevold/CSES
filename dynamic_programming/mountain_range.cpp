#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
typedef vector<int> vi;
typedef pair<int, int> pii;

void build_segment_tree(vector<int>& tree, vector<int>& arr, int node, int l, int r) {
    if (l == r) {
        tree[node] = arr[l];
        return;
    }

    int mid = (r - l) / 2 + l;

    build_segment_tree(tree, arr, 2 * node, l, mid);
    build_segment_tree(tree, arr, 2 * node + 1, mid + 1, r);

    tree[node] = max(tree[2 * node], tree[2 * node + 1]);
}

void update(vector<int>& tree, int node, int l, int r, int idx, int val) {
    if (l == r) {
        tree[node] = val;
        return;
    }

    int mid = (r - l) / 2 + l;

    if (idx <= mid) {
        update(tree, 2 * node, l, mid, idx, val);
    } else {
        update(tree, 2 * node + 1, mid + 1, r, idx, val);
    }

    tree[node] = max(tree[2 * node], tree[2 * node + 1]);
}

int query(vector<int>& tree, int node, int l, int r, int a, int b) {
    // utenfor
    if (r < a || l > b) {
        return INT_MIN;
    }

    // helt inni
    if (a <= l && r <= b) {
        return tree[node];
    }

    // delvis
    int mid = (r - l) / 2 + l;
    int left = query(tree, 2 * node, l, mid, a, b);
    int right = query(tree, 2 * node + 1, mid + 1, r, a, b);

    return max(left, right);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    vector<pii> arr(n, {0, 0});
    int i{};

    for (auto& [a, idx] : arr) {
        cin >> a;
        idx = i++;
    }

    vector<pii> lr(n, {0, 0});
    stack<int> id;
    int a;

    for (int i = 0; i < n; i++) {
        a = arr[i].first;

        while (!id.empty() && arr[id.top()].first < a) {
            id.pop();
        }

        if (id.empty()) {
            lr[i].first = -1;
        } else {
            lr[i].first = id.top();
        }

        id.push(i);
    }

    id = stack<int>();

    for (int i = n - 1; i >= 0; i--) {
        a = arr[i].first;

        while (!id.empty() && arr[id.top()].first < a) {
            id.pop();
        }

        if (id.empty()) {
            lr[i].second = n;
        } else {
            lr[i].second = id.top();
        }

        id.push(i);
    }

    vector<pii> sorted = arr;
    sort(sorted.begin(), sorted.end());

    vi dp_tree(4 * n, 0);
    vi dp(n, 0);

    for (int i = 0; i < n; i++) {
        int idx = sorted[i].second;
        auto [left, right] = lr[idx];

        int best = query(dp_tree, 1, 0, n - 1, left + 1, right - 1);
        dp[idx] += best + 1;

        update(dp_tree, 1, 0, n - 1, idx, dp[idx]);
    }

    int best{};

    for (auto& d : dp) {
        best = max(d, best);
    }

    cout << best << "\n";

    return 0;
}

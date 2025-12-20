#include <bits/stdc++.h>

using namespace std;

long long x[200005];

long long dfs(int u, long long lx, const vector<vector<int>>& mp, vector<map<long long, long long>>& mem) {
    auto mem_res = mem[u].find(lx);
    if (mem_res != mem[u].end()) {
        return mem_res->second;
    }

    long long ans = (lx != 0);
    for (int v : mp[u]) {
        if (lx == 0 || x[v] == x[u] + lx) {
            ans += dfs(v, x[u], mp, mem);
        }
    }
    return mem[u][lx] = ans % 998244353;
}

void sol() {
    int n, m;

    vector<vector<int>> edges;
    vector<map<long long, long long>> mem;

    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> x[i];
    }

    edges.resize(n + 1);
    mem.resize(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        edges[u].push_back(v);
    }

    long long ans = 0;
    for (int i = 1; i <= n; i++) {
        ans += dfs(i, 0, edges, mem);
    }

    cout << ans % 998244353 << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    int t;
    cin >> t;
    while (t--) {
        sol();
    }
    return 0;
}

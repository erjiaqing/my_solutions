#include <bits/stdc++.h>
using namespace std;

constexpr int64_t MOD = 1000000007;
constexpr int64_t MAXN = 100000;

vector<pair<int, int64_t>> edge[MAXN + 5];

int64_t dist[MAXN + 5];

void sol() {
    int n;
    cin >> n;
    memset(dist, 0x3f, sizeof(int64_t) * (n + 2));

    priority_queue<pair<int64_t, int>, vector<pair<int64_t, int>>, greater<pair<int64_t, int>>> pq;
    dist[n] = 0;
    pq.push(make_pair(0, n));

    while (!pq.empty()) {
        pair<int64_t, int> tp = pq.top(); pq.pop();
        int64_t d = tp.first;
        int node = tp.second;
        if (d != dist[node]) continue;
        for (const auto& e : edge[node]) {
            int len = e.second;
            int64_t to = e.first;
            if (to > n) break;
            if (dist[to] > d + len) {
                dist[to] = d + len;
                pq.push(make_pair(dist[to], to));
            }
        }
    }

    for (int i = 1; i < n; i++) {
        cout << dist[i] << (i == n - 1 ? "\n" : " ");
    }
}

int main() {
    for (int64_t i = 1; i <= MAXN; i++) {
        for (int64_t j = i + 1; j <= MAXN; j++) {
            int64_t len = i * j % MOD;
            if (len <= MAXN * 2) {
                edge[i].push_back(make_pair(j, len));
                edge[j].push_back(make_pair(i, len));
            } else {
                int64_t tt = (MOD - len) / i;
                j += tt;
            }
        }
    }

    for (int64_t i = 1; i <= MAXN; i++) {
        sort(edge[i].begin(), edge[i].end());
    }

    ios::sync_with_stdio(0);

    int t;

    cin >> t;
    while (t--) sol();

    return 0;
}

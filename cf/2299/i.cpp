#include <bits/stdc++.h>
using namespace std;

constexpr int MAXN = 200000 + 5;
using pii = pair<int, int>;

int points[MAXN][2];

map<int, int> mp;
int height[MAXN];

int main() {
    ios::sync_with_stdio(0);

    int n;
    cin >> n;

    int bottom_right = -1;
    for (int i = 0; i < n; i++) {
        cin >> points[i][0] >> points[i][1];

        if (points[i][1] == 0) {
            if (bottom_right == -1) bottom_right = i;
            else if (points[bottom_right][0] < points[i][0]) bottom_right = i;
        }
    }

    int current_height = 0;
    for (int i = bottom_right, j = 0; j < n; i++, j++) {
        if (i == n) i -= n;

        mp[points[i][0]] = points[i][1];
    }
    mp[points[bottom_right][0] + 1] = 0;

    int idx = 0;
    for (const auto& p : mp) {
        height[idx++] = p.second;
    }

    int cnt = 0;

    for (int i = 1; i < idx - 1; i++) {
        if (height[i] > height[i - 1] && height[i] > height[i + 1]) cnt++;
    }

    cout << cnt << endl;
    return 0;
}

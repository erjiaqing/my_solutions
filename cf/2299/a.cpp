#include <bits/stdc++.h>
using namespace std;

constexpr int maxn = 1 << 20;

int a[maxn];

int check(int l, int r) {
    if (l == r - 1) {
        if (abs(a[l] - a[r]) == 1) {
            return min(a[l], a[r]);
        } else {
            return -1;
        }
    }

    int mid = (l + r) / 2;
    int ql = check(l, mid);
    if (ql == -1) return -1;
    int qr = check(mid + 1, r);
    if (qr == -1) return -1;

    if (abs(ql - qr) == mid - l + 1) {
        return min(ql, qr);
    }
    return -1;
}

void sol() {
    int n;
    cin >> n;
    n = 1 << n;
    for (int i = 0; i < n; i++) cin >> a[i];

    cout << (check(0, n - 1) == -1 ? "no\n" : "yes\n");
}

int main() {
    ios::sync_with_stdio(0);

    int t;
    cin >> t;
    while (t--) sol();

    return 0;
}

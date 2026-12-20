#include <bits/stdc++.h>

using namespace std;

constexpr int MAXN = 1000000000;
constexpr int MAXP = 100000;

bool primet[MAXP];
vector<int> prime;

int main() {
    for (int i = 2; i < MAXP; i++) {
        if (primet[i]) continue;
        prime.push_back(i);
        for (int j = i + i; j < MAXP; j += i) {
            primet[j] = 1;
        }
    }

    int t;
    ios::sync_with_stdio(0);
    cin >> t;
    while (t--) {
        int ans = 1;
        int n;
        cin >> n;
        for (int p : prime) {
            if (n % p == 0) {
                ans = n / p;
                break;
            }
        }
        if (n >= 31 && n % 2 != 0) {
            // n = XY + YZ + ZX
            // min n = 2 * 3 + 3 * 5 + 5 * 2 = 31
            // n = 6a + 10b + 15, max(a + b + 1) -> b
            n = (n - 15) / 2;
            int n5 = (2 * n) % 3;
            int n3 = (n - 5 * n5) / 3;
            // cout << n3 << "x6 " << n5 << "x10 " << "+15\n";
            ans = max(ans, n3 + n5 + 1);
        }
        cout << ans << "\n";
    }
    return 0;
}

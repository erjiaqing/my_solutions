#include <bits/stdc++.h>

using namespace std;

long long even_sum[200000 + 5];

void sol(int n) {
    vector<long long> even;
    vector<long long> odd;

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        if (x % 2 == 0) {
            even.push_back(x);
        } else {
            odd.push_back(x);
        }
    }

    sort(even.begin(), even.end(), std::greater<long long>());
    sort(odd.begin(), odd.end(), std::greater<long long>());

    for (int i = 1; i <= even.size(); i++) {
        even_sum[i] = even_sum[i - 1] + even[i - 1];
    }

    if (odd.size() == 0) {
        for (int i = 1; i <= n; i++) {
            cout << 0 << ' ';
        }
    } else if (even.size() == 0) {
        for (int i = 1; i <= n; i++) {
            cout << odd[0] * (i % 2) << ' ';
        }
    } else {
        long long temp_ans = 0;
        for (int i = 1; i <= even.size() + 1; i++) {
            cout << odd[0] + even_sum[i - 1] << ' ';
        }

        for (int i = even.size() + 2; i <= n; i++) {
            if (i <= n - 1) {
                if ((i - even.size()) % 2 == 0) {
                    cout << odd[0] + even_sum[even.size() - 1] << ' ';
                } else {
                    cout << odd[0] + even_sum[even.size()] << ' ';
                }
            } else if (i == n) {
                if (odd.size() % 2 == 0) {
                    cout << 0;
                } else {
                    cout << odd[0] + even_sum[even.size()];
                }
            }
        }
    }

    cout << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        sol(n);
    }
    return 0;
}

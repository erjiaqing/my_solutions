#include <bits/stdc++.h>
using namespace std;

char s[3][20];

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < 3; i++) cin >> s[i];
    cout << s[0] << " " << s[1] << "\n";
    cout << s[1] << " " << s[2] << "\n";
    cout << s[2] << " " << s[0] << "\n";
    return 0;
}

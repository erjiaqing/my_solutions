#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200000 + 5;

struct seg_tree {
    long long sum;
    long long mem;
    int max_val;
}tree[MAXN*4];

int a[MAXN];
long long c[MAXN];
pair<int, int> cover[MAXN];
pair<int, int> val_pos[MAXN];

inline int LC(int x) { return x * 2; }
inline int RC(int x) { return x * 2 + 1; }

void init_tree(int i, int l, int r) {
    if (l == r) {
        tree[i].sum = c[l];
        tree[i].mem = -1;
        tree[i].max_val = a[l];
        return;
    }

    int mid = (l + r) / 2;
    init_tree(LC(i), l, mid);
    init_tree(RC(i), mid + 1, r);

    tree[i].max_val = max(tree[LC(i)].max_val, tree[RC(i)].max_val);
    tree[i].sum = tree[LC(i)].sum + tree[RC(i)].sum;
}

void push_down(int i, int l, int r) {
    if (tree[i].mem == -1) {
        return;
    }

    int mid = (l + r) / 2;

    tree[LC(i)].mem = tree[i].mem;
    tree[LC(i)].sum = tree[i].mem * (mid - l + 1);
    tree[RC(i)].mem = tree[i].mem;
    tree[RC(i)].sum = tree[i].mem * (r - mid);
    tree[i].mem = -1;
}

long long set_range(int i, int l, int r, int ql, int qr, long long val) {
    if (l >= ql && r <= qr) {
        tree[i].mem = val;
        tree[i].sum = val * (r - l + 1);
        return tree[i].sum;
    }

    int mid = (l + r) / 2;
    push_down(i, l, r);
    if (ql <= mid) {
        set_range(LC(i), l, mid, ql, qr, val);
    }
    if (qr > mid) {
        set_range(RC(i), mid + 1, r, ql, qr, val);
    }

    return tree[i].sum = tree[LC(i)].sum + tree[RC(i)].sum;
}

int find_range_max(int i, int l, int r, int ql, int qr) {
    if (l >= ql && r <= qr) {
        return tree[i].max_val;
    }
    int mid = (l + r) / 2;
    int left_ans = -1, right_ans = -1;
    if (ql <= mid) {
        left_ans = find_range_max(LC(i), l, mid, ql, qr);
    }
    if (qr > mid) {
        right_ans = find_range_max(RC(i), mid + 1, r, ql, qr);
    }
    return max(left_ans, right_ans);
}

int find_right_bound(int i, int n) {
    int left = i;
    for (int j = (1 << 20); j; j >>= 1) {
        if (i + j <= n && find_range_max(1, 1, n, left, i + j) <= a[left]) {
            i += j;
        }
    }
    return i;
}

int find_left_bound(int i, int n) {
    int right = i;
    for (int j = (1 << 20); j; j >>= 1) {
        if (i - j > 0 && find_range_max(1, 1, n, i - j, right) <= a[right]) {
            i -= j;
        }
    }
    return i;
}

void sol() {
    int n;
    cin >> n;

    int max_vals = 0;
    long long max_val_min = 1000000007;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        if (a[i] > max_vals) {
            max_vals = a[i];
        }
    }
    for (int i = 1; i <= n; i++) {
        cin >> c[i];
        val_pos[i] = make_pair(c[i], i);
        if (a[i] == max_vals) {
            max_val_min = min(max_val_min, c[i]);
        }
    }

    init_tree(1, 1, n);
    
    sort(&val_pos[1], &val_pos[n + 1]);
    for (int i = 1; i <= n; i++) {
        int lb = find_left_bound(i, n);
        int rb = find_right_bound(i, n);
        cover[i] = make_pair(lb, rb);
    }

    long long ans = 0;
    for (int i = n; i >= 1; i--) {
        int pos = val_pos[i].second;
        ans = set_range(1, 1, n, cover[pos].first, cover[pos].second, c[pos]);
    }

    cout << ans - max_val_min << ' ';
    for (int i = 1; i <= n; i++) {
        int p;
        cin >> p;
        ans = set_range(1, 1, n, cover[p].first, cover[p].second, 0);
        if (a[p] == max_vals) {
            max_val_min = 0;
        }
        cout << ans - max_val_min << ' ';
    }

    cout << '\n';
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

#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;

const int MAXN = 100000 + 5;
const int oo = 1000000007;
int h[MAXN], r[MAXN];

struct SegTree {
    int val;
    int lptr, rptr;

    void init() {
        val = lptr = rptr = 0;
    }
}TreeTall[MAXN * 30], TreeShort[MAXN * 30];
int alloc_tall = 0, alloc_short = 0;

void insert(SegTree* tree, int &ptr, int &alloc, int l, int r, int x, int v) {
    if (ptr == 0) {
        ptr = ++alloc;
        tree[ptr].init();
    }
    if (l == r) {
        tree[ptr].val = v;
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) insert(tree, tree[ptr].lptr, alloc, l, mid, x, v);
    else insert(tree, tree[ptr].rptr, alloc, mid + 1, r, x, v);

    tree[ptr].val = max(tree[tree[ptr].lptr].val, tree[tree[ptr].rptr].val);
}

int query(SegTree* tree, int ptr, int l, int r, int ql, int qr) {
    if (ptr == 0) return 0;
    if (l == ql && r == qr) return tree[ptr].val;

    int mid = (l + r) / 2;
    if (qr <= mid) return query(tree, tree[ptr].lptr, l, mid, ql, qr);
    else if (ql > mid) return query(tree, tree[ptr].rptr, mid + 1, r, ql, qr);
    else return max(query(tree, tree[ptr].lptr, l, mid, ql, mid), query(tree, tree[ptr].rptr, mid + 1, r, mid + 1, qr));
}

void sol() {
    int n;
    int ans = 0;

    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> h[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> r[i];
    }

    alloc_short = alloc_tall = 0;

    int root_tall = 0, root_short = 0;

    insert(TreeTall, root_tall, alloc_tall, 0, oo, oo, 0);
    insert(TreeShort, root_short, alloc_short, 0, oo, 0, 0);

    for (int i = 0; i < n; i++) {
        int pos1 = query(TreeTall, root_tall, 0, oo, h[i], oo) + r[i];
        int pos2 = query(TreeShort, root_short, 0, oo, 0, h[i]);

        int pos = max(pos1, pos2);

        ans = max(ans, pos + r[i]);

        // cerr << pos1 << " " << pos2 << endl;

        insert(TreeTall, root_tall, alloc_tall, 0, oo, h[i], pos);
        insert(TreeShort, root_short, alloc_short, 0, oo, h[i], pos + r[i]);
    }

    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(0);
    int t;
    cin >> t;
    while (t--) sol();
    return 0;
}

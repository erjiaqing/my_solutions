#include <bits/stdc++.h>

// PBDS
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

template <typename T>
struct OrderedMultisetDesc {
    using Node = pair<T, int>;
    using PBDS = tree<
        Node,
        null_type,
        greater<Node>,
        rb_tree_tag,
        tree_order_statistics_node_update
    >;

    PBDS st;
    int timer = 0;

    void insert(T x) {
        st.insert({x, timer++});
    }

    bool erase_one(T x) {
        auto it = st.lower_bound({x, numeric_limits<int>::max()});
        if (it != st.end() && it->first == x) {
            st.erase(it);
            return true;
        }
        return false;
    }

    int order_of_key(T x) const {
        return st.order_of_key({x, numeric_limits<int>::max()});
    }
};

constexpr int MAXN = 300000 + 5;
constexpr int MAXS = 55;

char name[MAXN][MAXS];
int l[MAXN];
int r[MAXN];
int ans[MAXN][2];
int name_order[MAXN];

void sol() {
    int n;
    cin >> n;

    OrderedMultisetDesc<int> min_rank, max_rank;

    for (int i = 0; i < n; i++) {
        int c, w;
        cin >> name[i] >> c >> w;
        l[i] = c - w;
        r[i] = c + w;

        min_rank.insert(l[i]);
        max_rank.insert(r[i]);

        name_order[i] = i;
    }

    for (int i = 0; i < n; i++) {
        min_rank.erase_one(l[i]);
        max_rank.erase_one(r[i]);

        ans[i][0] = min_rank.order_of_key(r[i]) + 1;
        ans[i][1] = max_rank.order_of_key(l[i]) + 1;

        min_rank.insert(l[i]);
        max_rank.insert(r[i]);
    }

    sort(&name_order[0], &name_order[n], [](int a, int b) {
        return strcmp(name[a], name[b]) < 0;
    });

    for (int i = 0; i < n; i++) {
        int idx = name_order[i];
        printf("%s %d %d\n", name[idx], ans[idx][0], ans[idx][1]);
    }
}

int main() {
    ios::sync_with_stdio(0);

    int t;
    cin >> t;
    while (t--) sol();

    return 0;
}

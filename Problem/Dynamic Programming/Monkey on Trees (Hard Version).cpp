//https://codeforces.com/contest/2302/problem/B
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);


const int N = 5e5 + 5;
const int INF = 1e9;

struct Node {
    int mx;
    int lazy;
    Node() {
        mx = -INF;
        lazy = 0;
    }
    Node(int x) : mx(x), lazy(0) {}
};

int a[N];
Node segtree[4 * N];

Node combine(Node left, Node right) {
    Node node = Node();
    node.mx = max(left.mx, right.mx);
    return node;
}

void compose(int parent, int child) {
    segtree[child].lazy += segtree[parent].lazy;
}

void apply(int node, int l, int r) {
    segtree[node].mx += segtree[node].lazy;
    if (l != r) {
        compose(node, 2 * node + 1);
        compose(node, 2 * node + 2);
    }
    segtree[node].lazy = 0;
}

void incUpdate(int node, int l, int r, int lq, int rq, ll add) {
    if (l > rq || lq > r || lq > rq) {
        return;
    }
    if (l >= lq && r <= rq) {
        segtree[node].lazy += add;
        return;
    }
    apply(node, l, r);
    int mid = (l + r) / 2;
    incUpdate(node * 2 + 1, l, mid, lq, rq, add);
    incUpdate(node * 2 + 2, mid + 1, r, lq, rq, add);
    apply(2 * node + 1, l, mid);
    apply(2 * node + 2, mid + 1, r);
    segtree[node] = combine(segtree[2 * node + 1], segtree[2 * node + 2]);
}

void setUpdate(int node, int l, int r, int lq, int rq, int val) {
    if (l > rq || lq > r || lq > rq) {
        return;
    }
    apply(node, l, r);
    if (l >= lq && r <= rq) {
        segtree[node].mx = max(segtree[node].mx, val);
        return;
    }
    int mid = (l + r) / 2;
    setUpdate(node * 2 + 1, l, mid, lq, rq, val);
    setUpdate(node * 2 + 2, mid + 1, r, lq, rq, val);
    apply(2 * node + 1, l, mid);
    apply(2 * node + 2, mid + 1, r);
    segtree[node] = combine(segtree[2 * node + 1], segtree[2 * node + 2]);
}

int getMax(int l, int r, int lq, int rq, int node) {
    if (l > rq || lq > r || lq > rq) {
        return -INF;
    }
    apply(node, l, r);
    if (l >= lq && r <= rq) {
        return segtree[node].mx;
    }
    int mid = (l + r) / 2;
    return max(getMax(l, mid, lq, rq, 2 * node + 1), getMax(mid + 1, r, lq, rq, 2 * node + 2));
}

void build(int l, int r, int node) {
    if (l > r) {
        return;
    }
    if (l == r) {
        segtree[node] = Node(-INF);
        return;
    }
    int mid = (l + r) / 2;
    build(l, mid, node * 2 + 1);
    build(mid + 1, r, node * 2 + 2);
    segtree[node] = combine(segtree[2 * node + 1], segtree[2 * node + 2]);
}


int main() {
    IOS;
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> a;
        for (int i = 0; i < n; i++) {
            int x, h;
            cin >> x >> h;
            a.push_back(x + h);
        }
        if (a.back() - a[0] > n + 1) {
            cout << -1 << endl;
            continue;
        }
        if (a[0] >= a.back()) {
            cout << 0 << endl;
            continue;
        }
        if (a[0] == a.back() - 1) {
            cout << 1 << endl;
            continue;
        }
        vector<int> id;
        for (int i = a[0] + 1; i < a.back(); i++) {
            id.push_back(i);
        }
        int m = id.size();
        build(0, m, 0);
        setUpdate(0, 0, m, 0, 0, 0);
        for (int i = 1; i < n - 1; i++) {
            auto it = lower_bound(id.begin(), id.end(), a[i]);
            int j;
            if (it == id.end() || *it != a[i]) {
                j = -1;
            } else {
                j = it - id.begin();
            }
            if (j == -1) {
                incUpdate(0, 0, m, 0, m, 1);
            } else {
                int x = getMax(0, m, j, j, 0);
                incUpdate(0, 0, m, 0, j - 1, 1);
                incUpdate(0, 0, m, j + 1, m, 1);
                setUpdate(0, 0, m, j + 1, j + 1, x + 1);
            }
        }
        int sz = getMax(0, m, 0, m - 1, 0);
        if (n - 2 - sz <= k) {
            cout << -1 << endl;
        } else {
            cout << m + 1 << endl;
        }

    }

    return 0;
}

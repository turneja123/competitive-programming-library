//https://www.luogu.com.cn/problem/P3521
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 2e5 + 5;
const int MAX = 4e6 + 5;

int sz[N];
int root[N];
int parent[N];
vector<int> st[N];

struct Node {
    int sum;
    int left;
    int right;
    Node() {
        sum = 0;
        left = -1;
        right = -1;
    }
};

Node nodes[MAX];
int idx = 0;

int query(int node, int l, int r, int lq, int rq) {
    if (r < lq || l > rq) {
        return 0;
    }
    if (lq <= l && rq >= r) {
        return nodes[node].sum;
    }
    int mid = (l + r) / 2, ans = 0;
    if (nodes[node].left != -1) {
        ans += query(nodes[node].left, l, mid, lq, rq);
    }
    if (nodes[node].right != -1) {
        ans += query(nodes[node].right, mid + 1, r, lq, rq);
    }
    return ans;
}

int unite(int node_a, int node_b, int l, int r) {
    if (node_a == -1) {
        return node_b;
    }
    if (node_b == -1) {
        return node_a;
    }
    nodes[node_b].sum += nodes[node_a].sum;
    if (l == r) {
        return node_b;
    }

    int mid = (l + r) / 2;
    nodes[node_b].left = unite(nodes[node_a].left, nodes[node_b].left, l, mid);
    nodes[node_b].right = unite(nodes[node_a].right, nodes[node_b].right, mid + 1, r);
    return node_b;
}

void update(int node, int l, int r, int ind, int val) {
    if (l == r) {
        nodes[node].sum += val;
        return;
    }
    int mid = (l + r) / 2;
    if (ind <= mid) {
        if (nodes[node].left == -1) {
            nodes[node].left = idx;
            nodes[idx++] = Node();
        }
        update(nodes[node].left, l, mid, ind, val);
    } else {
        if (nodes[node].right == -1) {
            nodes[node].right = idx;
            nodes[idx++] = Node();
        }
        update(nodes[node].right, mid + 1, r, ind, val);
    }
    nodes[node].sum = 0;
    if (nodes[node].left != -1) {
        nodes[node].sum += nodes[nodes[node].left].sum;
    }
    if (nodes[node].right != -1) {
        nodes[node].sum += nodes[nodes[node].right].sum;
    }

    return;

}

int dsu_find(int p) {
    if (parent[p] == p) {
        return p;
    }
    parent[p] = dsu_find(parent[p]);
    return parent[p];
}

int dsu_merge(int a, int b, int n) {
    if (sz[a] > sz[b]) {
        swap(a, b);
    }
    parent[a] = b;
    sz[b] += sz[a];
    root[b] = unite(root[a], root[b], 0, n);
    for (int x : st[a]) {
        st[b].push_back(x);
    }
    st[a].clear();

    return b;
}

int ptr = 0;
ll inv = 0;

int dfs(int n) {
    int x;
    cin >> x;
    if (x == 0) {
        int l = dfs(n);
        int r = dfs(n);
        ll cand = 0;
        if (sz[l] < sz[r]) {
            for (int x : st[l]) {
                cand += query(root[r], 0, n, 0, x);
            }
        } else {
            for (int x : st[r]) {
                cand += query(root[l], 0, n, x, n);
            }
        }
        inv += min(cand, (ll)sz[l] * sz[r] - cand);
        return dsu_merge(l, r, n);
    } else {
        root[ptr] = idx;
        nodes[idx++] = Node();
        update(root[ptr], 0, n, x, 1);
        st[ptr].push_back(x);
        return ptr++;
    }

}


int main() {
    IOS;
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        sz[i] = 1;
        parent[i] = i;
    }
    dfs(n);
    cout << inv;

    return 0;
}

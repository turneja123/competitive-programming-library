//https://arena.petlja.org/sr-Latn-RS/competition/arhiva-bc-2018-02qualsr2#tab_145184
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 2e4 + 5;
const int Q = 1e5 + 5;
const int MAX = 5e5 + 5;

int ans_mx1[Q];
int ans_mx2[Q];
int ans[Q];

int depth[N];
int tin[N];

vector<int> adj[N];
vector<tuple<int, int, int>> ask[N];
vector<tuple<int, int, int>> ask_pref[N];
vector<tuple<int, int, int>> ask_suf[N];

int mx = -1, who = -1;
int timer = 0;

struct Node {
    int mx;
    int who;
    int left;
    int right;
    Node() {
        mx = -1;
        who = -1;
        left = -1;
        right = -1;
    }
};

struct DSU {
    int parent[N];
    int sz[N];
    int root[N];

    Node nodes[MAX];
    int idx = 0;

    void query(int node, int l, int r, int lq, int rq) {
        if (r < lq || l > rq) {
            return;
        }
        if (lq <= l && rq >= r) {
            if (nodes[node].mx > mx) {
                mx = nodes[node].mx;
                who = nodes[node].who;
            }
            return;
        }
        int mid = (l + r) / 2;
        if (nodes[node].left != -1) {
            query(nodes[node].left, l, mid, lq, rq);
        }
        if (nodes[node].right != -1) {
            query(nodes[node].right, mid + 1, r, lq, rq);
        }
        return;
    }

    int unite(int node_a, int node_b, int l, int r) {
        if (node_a == -1) {
            return node_b;
        }
        if (node_b == -1) {
            return node_a;
        }

        if (l == r) {
            return (nodes[node_a].mx > nodes[node_b].mx ? node_a : node_b);
        }

        int mid = (l + r) / 2;
        nodes[node_b].left = unite(nodes[node_a].left, nodes[node_b].left, l, mid);
        nodes[node_b].right = unite(nodes[node_a].right, nodes[node_b].right, mid + 1, r);
        if (nodes[node_a].mx > nodes[node_b].mx) {
            nodes[node_b].mx = nodes[node_a].mx;
            nodes[node_b].who = nodes[node_a].who;
        }

        return node_b;
    }

    void update(int node, int l, int r, int ind, int val) {
        if (l == r) {
            if (val > nodes[node].mx) {
                nodes[node].mx = val;
                nodes[node].who = ind;
            }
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
        nodes[node].mx = -1;
        nodes[node].who = -1;

        if (nodes[node].left != -1 && nodes[nodes[node].left].mx > nodes[node].mx){
            nodes[node].mx = nodes[nodes[node].left].mx;
            nodes[node].who = nodes[nodes[node].left].who;
        }
        if (nodes[node].right != -1 && nodes[nodes[node].right].mx > nodes[node].mx){
            nodes[node].mx = nodes[nodes[node].right].mx;
            nodes[node].who = nodes[nodes[node].right].who;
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

    void dsu_merge(int a, int b) {
        a = dsu_find(a);
        b = dsu_find(b);
        if (a == b) {
            return;
        }
        if (sz[a] > sz[b]) {
            swap(a, b);
        }
        parent[a] = b;
        sz[b] += sz[a];
        root[b] = unite(root[a], root[b], 0, N);

        return;
    }

};

DSU dsu[3];

void dfs(int u, int p) {
    tin[u] = timer++;

    vector<int> child;
    for (int v : adj[u]) {
        if (v != p) {
            depth[v] = depth[u] + 1;
            dfs(v, u);
            child.push_back(v);
        }
    }
    int m = child.size();
    for (int v : child) {
        dsu[0].dsu_merge(u, v);
    }

    int a = dsu[0].dsu_find(u);
    for (auto [l, r, i] : ask[u]) {
        mx = -1, who = -1;
        dsu[0].query(dsu[0].root[a], 0, N, l, r);
        if (mx != -1) {
            ans_mx1[i] = mx;
            int lf = 0, rt = m - 1, spl;
            while (lf <= rt) {
                int mid = (lf + rt) / 2;
                if (tin[child[mid]] <= tin[who]) {
                    spl = mid;
                    lf = mid + 1;
                } else {
                    rt = mid - 1;
                }
            }
            if (spl != 0) {
                ask_pref[spl - 1].push_back({l, r, i});
            }
            if (spl != m - 1) {
                ask_suf[spl + 1].push_back({l, r, i});
            }
        }
    }
    for (int i = 0; i < m; i++) {
        int v = child[i];
        dsu[1].dsu_merge(u, v);
        int a = dsu[1].dsu_find(u);
        for (auto [l, r, i] : ask_pref[i]) {
            mx = -1, who = -1;
            dsu[1].query(dsu[1].root[a], 0, N, l, r);
            if (mx > ans_mx2[i]) {
                ans_mx2[i] = mx;
            }
        }
    }
    for (int i = m - 1; i >= 0; i--) {
        int v = child[i];
        dsu[2].dsu_merge(u, v);
        int a = dsu[2].dsu_find(u);
        for (auto [l, r, i] : ask_suf[i]) {
            mx = -1, who = -1;
            dsu[2].query(dsu[2].root[a], 0, N, l, r);
            if (mx > ans_mx2[i]) {
                ans_mx2[i] = mx;
            }
        }
    }
    for (auto [l, r, i] : ask[u]) {
        if (u >= l && u <= r) {
            if (ans_mx1[i] == -1) {
                ans_mx1[i] = depth[u];
            } else if (ans_mx2[i] == -1) {
                ans_mx2[i] = depth[u];
            }
        }
        if (ans_mx2[i] == -1) {
            ans[i] = -1;
        } else {
            ans[i] = ans_mx1[i] + ans_mx2[i] - 2 * depth[u];
        }
    }

    for (int i = 0; i < m; i++) {
        ask_pref[i].clear();
        ask_suf[i].clear();
    }

    for (int j = 0; j < 3; j++) {
        int a = dsu[j].dsu_find(u);
        dsu[j].update(dsu[j].root[a], 0, N, u, depth[u]);
    }

    return;
}



int main() {
    IOS;
    int t;
    cin >> t;
    while (t--) {
        int n, q;
        cin >> n >> q;
        for (int j = 0; j < 3; j++) {
            for (int i = 0; i < n; i++) {
                dsu[j].parent[i] = i;
                dsu[j].sz[i] = 1;
                dsu[j].root[i] = i;
                dsu[j].nodes[dsu[j].idx++] = Node();
            }

        }
        for (int i = 1; i < n; i++) {
            int u;
            cin >> u;
            u--;
            adj[u].push_back(i);
            adj[i].push_back(u);
        }
        for (int i = 0; i < q; i++) {
            ans_mx1[i] = -1;
            ans_mx2[i] = -1;
            int u, l, r;
            cin >> u >> l >> r;
            u--, l--, r--;
            ask[u].push_back({l, r, i});
        }

        dfs(0, -1);
        for (int i = 0; i < q; i++) {
            cout << ans[i] << endl;
        }
        for (int i = 0; i < n; i++) {
            adj[i].clear();
            ask[i].clear();
        }
        dsu[0].idx = 0;
        dsu[1].idx = 0;
        dsu[2].idx = 0;
        timer = 0;

    }


    return 0;
}

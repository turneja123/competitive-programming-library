//https://codeforces.com/contest/1824/problem/C
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 1e5 + 5;

struct CustomSet {
    map<int, int> mp;
    int add_x, add_y;
    int mn;
    int other;

    CustomSet() {
        add_x = 0, add_y = 0;
        mn = 0;
        other = 1;
    }
};

vector<int> adj[N];
int c[N];
CustomSet st[N];
int parent[N];

int dsu_find(int p) {
    if (parent[p] == p) {
        return p;
    }
    parent[p] = dsu_find(parent[p]);
    return parent[p];
}

void dsu_merge(int a, int b) {
    if (st[a].mp.size() > st[b].mp.size()) {
        swap(a, b);
    }
    parent[a] = b;
    if (st[a].mp.empty()) {
        return;
    }

    vector<pair<int, int>> upd;
    for (auto i : st[a].mp) {
        int x = i.first, y = i.second;
        x ^= st[a].add_x;
        auto it = st[b].mp.find(x ^ st[b].add_x);
        if (it == st[b].mp.end()) {
            upd.push_back({x, y + st[a].add_y + st[b].other});
        } else {
            upd.push_back({x, y + st[a].add_y + it->second + st[b].add_y});
        }
    }
    st[b].add_y += st[a].other;
    st[b].mn += st[a].other;
    st[b].other += st[a].other;
    for (auto [x, y] : upd) {
        auto it = st[b].mp.find(x ^ st[b].add_x);
        if (it == st[b].mp.end()) {
            st[b].mp[x ^ st[b].add_x] = y - st[b].add_y;
            st[b].mn = min(st[b].mn, y);
        } else {
            st[b].mp[x ^ st[b].add_x] = min(st[b].mp[x ^ st[b].add_x], y - st[b].add_y);
            st[b].mn = min(st[b].mn, y);
        }
    }

    return;
}

void dfs(int u, int p) {
    vector<int> child;
    for (int v : adj[u]) {
        if (v != p) {
            dfs(v, u);
            child.push_back(v);
        }
    }
    if (child.empty()) {
        st[u].mp[0] = 0;
        st[u].add_x ^= c[u];
        return;
    }
    for (int v : child) {
        int a = dsu_find(u), b = dsu_find(v);
        dsu_merge(a, b);
    }
    int a = dsu_find(u);
    if (st[a].other > st[a].mn + 1) {
        for (auto it = st[a].mp.begin(); it != st[a].mp.end();) {
            if (it->second + st[a].add_y > st[a].mn) {
                it = st[a].mp.erase(it);
            } else {
                it++;
            }
        }
        st[a].other = st[a].mn + 1;
    }
    st[a].add_x ^= c[u];
}

int main() {
    IOS;
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> c[i];
        parent[i] = i;
    }
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(0, -1);
    int ans = n;
    int a = dsu_find(0);
    for (auto i : st[a].mp) {
        int x = i.first, y = i.second;
        x ^= st[a].add_x;
        y += st[a].add_y;
        if (x != 0) {
            y++;
        }
        ans = min(ans, y);
    }
    cout << ans;
    return 0;
}

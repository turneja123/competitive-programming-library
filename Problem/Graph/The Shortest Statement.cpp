//https://codeforces.com/contest/1051/problem/F
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 1e5 + 5;
const int K = 18;
const ll INF = 1e18;

vector<tuple<int, int, int>> adj[N];
vector<tuple<int, int, int>> edges;

int spn[N];
int vis[N];
ll depth[N];


int tin[N];
int tout[N];
int up[K][N];
int timer = 0;

void dfs(int u, int p) {
    vis[u] = 1;
    tin[u] = timer++;
    up[0][u] = p;
    for (int k = 1; k < K; k++) {
        up[k][u] = up[k - 1][up[k - 1][u]];
    }
    for (auto [v, wt, e] : adj[u]) {
        if (!vis[v]) {
            spn[e] = 1;
            depth[v] = depth[u] + wt;
            dfs(v, u);
        }
    }
    tout[u] = timer++;
}

bool is_ancestor(int u, int v) {
    return tin[u] <= tin[v] && tout[u] >= tout[v];
}

int lca(int u, int v) {
    if (is_ancestor(u, v)) {
        return u;
    }
    if (is_ancestor(v, u)) {
        return v;
    }
    for (int k = K - 1; k >= 0; k--) {
        if (!is_ancestor(up[k][u], v)) {
            u = up[k][u];
        }
    }
    return up[0][u];
}

vector<ll> dijkstra(int u, int n) {
    vector<ll> dist(n, INF);
    dist[u] = 0;
    priority_queue<pair<ll, int>> pq;
    pq.push({0, u});
    while (pq.size()) {
        auto [d, u] = pq.top();
        pq.pop();
        d = -d;
        if (dist[u] != d) {
            continue;
        }
        for (auto [v, wt, e] : adj[u]) {
            if (dist[v] > d + wt) {
                dist[v] = d + wt;
                pq.push({-dist[v], v});
            }
        }

    }
    return dist;
}

int main() {
    IOS;
    int n, m, q;
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v, wt;
        cin >> u >> v >> wt;
        u--, v--;
        adj[u].push_back({v, wt, i});
        adj[v].push_back({u, wt, i});
        edges.push_back({u, v, wt});
    }
    dfs(0, 0);
    vector<int> cand;
    for (int i = 0; i < m; i++) {
        if (!spn[i]) {
            auto [u, v, wt] = edges[i];
            cand.push_back(u);
            cand.push_back(v);
        }
    }
    vector<vector<ll>> dists;
    for (int u : cand) {
        dists.push_back(dijkstra(u, n));
    }
    cin >> q;
    for (int i = 0; i < q; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        int l = lca(u, v);
        ll ans = depth[u] + depth[v] - 2 * depth[l];
        for (int j = 0; j < cand.size(); j++) {
            int c = cand[j];
            int l = lca(u, c);
            ans = min(ans, depth[u] + depth[c] - 2 * depth[l] + dists[j][v]);
        }
        cout << ans << endl;
    }

    return 0;
}

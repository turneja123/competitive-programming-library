//https://codeforces.com/contest/2302/problem/F1
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

struct Matching {
    int n, m;
    vector<vector<int>> adj;
    vector<int> dist, pairU, pairV;
    vector<int> l, r;

    Matching(int _n, vector<int> _l, vector<int> _r) {
        n = _n;
        m = _n;
        adj.resize(n);
        dist.resize(n);
        pairU.resize(n, -1);
        pairV.resize(m, -1);
        l = _l;
        r = _r;
    }

    bool edge(int u, int v) {
        return (u != v) && !(r[u] < l[v] || r[v] < l[u]);
    }

    int bfs() {
        fill(dist.begin(), dist.end(), -1);
        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (pairU[i] == -1) {
                q.push(i);
                dist[i] = 0;
            }
        }
        int ok = 0;
        while (q.size()) {
            int u = q.front();
            q.pop();
            for (int v = 0; v < n; v++) {
                if (!edge(u, v)) {
                    continue;
                }
                if (pairV[v] == -1) {
                    ok = 1;
                } else {
                    int x = pairV[v];
                    if (dist[x] == -1) {
                        dist[x] = dist[u] + 1;
                        q.push(x);
                    }
                }
            }
        }
        return ok;
    }
    int dfs(int u) {
        for (int v = 0; v < n; v++) {
            if (!edge(u, v)) {
                continue;
            }
            if (pairV[v] == -1) {
                pairU[u] = v;
                pairV[v] = u;
                return 1;
            }
            int x = pairV[v];
            if (dist[x] == dist[u] + 1 && dfs(x)) {
                pairU[u] = v;
                pairV[v] = u;
                return 1;
            }
        }
        dist[u] = -1;
        return 0;
    }

    int matching() {
        int ans = 0;
        while (bfs()) {
            for (int i = 0; i < n; i++) {
                if (pairU[i] == -1 && dfs(i)) {
                    ans++;
                }
            }
        }
        return ans;
    }

    void print() {
        vector<int> ord(n);
        vector<int> ans(n);
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int u, int v) {return r[u] < r[v];});
        for (int u : ord) {
            while (!ans[u]) {
                int v = pairU[u];
                ans[u] = min(r[u], r[v]);
                ans[v] = min(r[u], r[v]);
                u = pairU[v];
            }
        }
        cout << "YES" << endl;
        for (int i = 0; i < n; i++) {
            cout << ans[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    IOS;
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> l(n), r(n);
        for (int i = 0; i < n; i++) {
            cin >> l[i] >> r[i];
        }
        Matching mc = Matching(n, l, r);
        if (mc.matching() != n) {
            cout << "NO" << endl;
        } else {
            mc.print();
        }
    }

    return 0;
}

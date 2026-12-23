//https://codeforces.com/contest/2285/problem/F
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 2e5 + 5;
const int SQ = 500;

class BITSET {
public:
    using ubig = unsigned long long;
    int sz;
    vector<ubig> blocks;
    BITSET(int n) : sz(n) {
        int len = (n + 8 * (int)sizeof(ubig) - 1) / (8 * (int)sizeof(ubig));
        blocks.assign(len, 0ULL);
    }
    void set(int i) {
        int block = i / (8 * (int)sizeof(ubig));
        int offset = i % (8 * (int)sizeof(ubig));
        blocks[block] |= (1ULL << offset);
    }
    bool test(int i) const {
        int block = i / (8 * (int)sizeof(ubig));
        int offset = i % (8 * (int)sizeof(ubig));
        return (blocks[block] >> offset) & 1ULL;
    }
    BITSET& reset() {
        fill(blocks.begin(), blocks.end(), 0ULL);
        return *this;
    }
    BITSET& operator|=(const BITSET& other) {
        assert(blocks.size() == other.blocks.size());
        for (size_t i = 0; i < blocks.size(); i++)
            blocks[i] |= other.blocks[i];
        return *this;
    }
};

int parent[N];
int sz[N];
int sum[N];
int id[N];
int base[N];
bool own[N];

vector<int> adj[N];
vector<int> comp[N];
vector<BITSET> bs;
vector<int> pool;

int dsu_find(int a) {
    if (parent[a] == a) {
        return a;
    }
    return parent[a] = dsu_find(parent[a]);
}

int get_bitset(int n) {
    if (pool.empty()) {
        bs.push_back(BITSET(n));
        return bs.size() - 1;
    }
    int x = pool.back();
    pool.pop_back();
    return x;
}

void add(int x, int a) {
    for (int u : comp[a]) {
        for (int v : adj[u]) {
            bs[x].set(v);
        }
    }
}

bool chk(int a, int b) {
    if (id[a] == -1 && id[b] == -1) {
        if (comp[a].size() + sum[a] > comp[b].size() + sum[b]) {
            swap(a, b);
        }
        for (int u : comp[a]) {
            for (int v : adj[u]) {
                if (dsu_find(v) == b) {
                    return true;
                }
            }
        }
        return false;
    }
    if (id[b] == -1 || (id[a] != -1 && comp[a].size() > comp[b].size())) {
        swap(a, b);
    }
    for (int u : comp[a]) {
        if (bs[id[b]].test(u)) {
            return true;
        }
    }
    return false;
}

void dsu_unite(int a, int b, int n) {
    int x = -1;
    if (id[a] != -1 || id[b] != -1 || sum[a] + sum[b] > SQ) {
        if (own[b] || (!own[a] && id[a] == -1)) {
            swap(a, b);
        }
        if (own[a]) {
            x = id[a];
        } else {
            x = get_bitset(n);
            if (id[a] != -1) {
                bs[x] = bs[id[a]];
            } else {
                bs[x].reset();
                add(x, a);
            }
        }
        if (id[b] != -1) {
            bs[x] |= bs[id[b]];
            if (own[b]) {
                pool.push_back(id[b]);
            }
        } else {
            add(x, b);
        }
    }
    if (sz[b] > sz[a]) {
        swap(a, b);
    }
    sz[a] += sz[b];
    sum[a] += sum[b];
    parent[b] = a;
    for (int u : comp[b]) {
        comp[a].push_back(u);
    }
    comp[b].clear();
    id[a] = x;
    own[a] = x != -1;
}

void restore(int a) {
    if (own[a]) {
        pool.push_back(id[a]);
    }
    vector<int> nodes;
    swap(nodes, comp[a]);
    for (int u : nodes) {
        parent[u] = u;
        sz[u] = 1;
        sum[u] = adj[u].size();
        id[u] = base[u];
        own[u] = false;
        comp[u].push_back(u);
    }
}

int main() {
    IOS;
    int t;
    cin >> t;
    while (t--) {
        int n, m, q;
        cin >> n >> m >> q;
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            u--, v--;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        for (int i = 0; i < n; i++) {
            base[i] = -1;
            if (adj[i].size() > SQ) {
                base[i] = get_bitset(n);
                for (int v : adj[i]) {
                    bs[base[i]].set(v);
                }
            }
            parent[i] = i;
            sz[i] = 1;
            sum[i] = adj[i].size();
            id[i] = base[i];
            own[i] = false;
            comp[i].push_back(i);
        }
        int ans = n;
        for (int i = 0; i < q; i++) {
            int u, v;
            cin >> u >> v;
            u--, v--;
            int a = dsu_find(u), b = dsu_find(v);
            if (a != b) {
                if (chk(a, b)) {
                    ans += sz[a] + sz[b] - 2;
                    restore(a);
                    restore(b);
                } else {
                    dsu_unite(a, b, n);
                    ans--;
                }
            }
            cout << ans << endl;
        }
        for (int i = 0; i < n; i++) {
            adj[i].clear();
            comp[i].clear();
        }
        bs.clear();
        pool.clear();
    }

    return 0;
}

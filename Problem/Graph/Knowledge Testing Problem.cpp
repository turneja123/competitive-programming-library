//https://qoj.ac/contest/2511/problem/14115
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 1e4 + 5;
const ll INF = 1e18;

ll dist[N][10][10];
ll dist_nx[N][10][10];
ll aux[10][10];

struct Node {
    int sentinel;
    ll dp[10][10];
    int l, r;

    Node() {
        sentinel = 1;
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                dp[i][j] = INF;
            }
        }
    }
    Node(int g) {
        sentinel = 0;
        l = g, r = g;
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                dp[i][j] = dist[g][i][j];
            }
        }
    }
};

Node segtree[4 * N];

Node combine(Node left, Node right) {
    if (left.sentinel) {
        return right;
    }
    if (right.sentinel) {
        return left;
    }
    Node node = Node();
    node.sentinel = 0;
    node.l = left.l;
    node.r = right.r;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            aux[i][j] = INF;
        }
    }
    int g = left.r;

    for (int y = 0; y < 10; y++) {
        for (int k = 0; k < 10; k++) {
            for (int i = 0; i < 10; i++) {
                aux[y][k] = min(aux[y][k], dist_nx[g][y][i] + right.dp[i][k]);
            }
        }
    }
    for (int x = 0; x < 10; x++) {
        for (int y = 0; y < 10; y++) {
            for (int k = 0; k < 10; k++) {
                node.dp[x][k] = min(node.dp[x][k], left.dp[x][y] + aux[y][k]);
            }
        }
    }
    return node;
}

Node query(int l, int r, int lq, int rq, int node) {
    if (l > rq || r < lq) {
        Node sentinel;
        return sentinel;
    }

    if (lq <= l && rq >= r) {
        return segtree[node];
    }

    int mid = (l + r) / 2;
    return combine(query(l, mid, lq, rq, 2 * node + 1), query(mid + 1, r, lq, rq, 2 * node + 2));
}

void build(int l, int r, int node) {
    if (l > r) {
        return;
    }
    if (l == r) {
        segtree[node] = Node(l);
        return;
    }

    int mid = (l + r) / 2;
    build(l, mid, 2 * node + 1);
    build(mid + 1, r, 2 * node + 2);
    segtree[node] = combine(segtree[2 * node + 1], segtree[2 * node + 2]);
}

int main() {
    IOS;
    int n, e, q;
    cin >> n >> e >> q;
    int m = (n + 9) / 10;
    for (int g = 0; g < m; g++) {
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                dist[g][i][j] = INF;
                dist_nx[g][i][j] = INF;
            }
            dist[g][i][i] = 0;
        }
    }

    for (int i = 0; i < e; i++) {
        int u, v; ll wt;
        cin >> u >> v >> wt;
        u--, v--;
        if (u > v) {
            swap(u, v);
        }
        if (u / 10 == v / 10) {
            dist[u / 10][u % 10][v % 10] = min(dist[u / 10][u % 10][v % 10], wt);
            dist[u / 10][v % 10][u % 10] = min(dist[u / 10][v % 10][u % 10], wt);
        } else {
            dist_nx[u / 10][u % 10][v % 10] = min(dist_nx[u / 10][u % 10][v % 10], wt);
        }
    }
    for (int g = 0; g < m; g++) {
        for (int k = 0; k < 10; k++) {
            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 10; j++) {
                    dist[g][i][j] = min(dist[g][i][j], dist[g][i][k] + dist[g][k][j]);
                }
            }
        }
    }
    for (int g = 1; g < m; g++) {
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                aux[i][j] = INF;
            }
        }
        for (int k = 0; k < 10; k++) {
            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 10; j++) {
                    aux[i][j] = min(aux[i][j], dist[g - 1][i][k] + dist_nx[g - 1][k][j]);
                }
            }
        }
        for (int k = 0; k < 10; k++) {
            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 10; j++) {
                    dist[g][i][j] = min(dist[g][i][j], dist_nx[g - 1][k][i] + aux[k][j]);
                }
            }
        }
        for (int k = 0; k < 10; k++) {
            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 10; j++) {
                    dist[g][i][j] = min(dist[g][i][j], dist[g][i][k] + dist[g][k][j]);
                }
            }
        }
    }
    for (int g = m - 2; g >= 0; g--) {
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                aux[i][j] = INF;
            }
        }
        for (int k = 0; k < 10; k++) {
            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 10; j++) {
                    aux[i][j] = min(aux[i][j], dist_nx[g][i][k] + dist[g + 1][k][j]);
                }
            }
        }
        for (int k = 0; k < 10; k++) {
            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 10; j++) {
                    dist[g][i][j] = min(dist[g][i][j], aux[i][k] + dist_nx[g][j][k]);
                }
            }
        }
        for (int k = 0; k < 10; k++) {
            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 10; j++) {
                    dist[g][i][j] = min(dist[g][i][j], dist[g][i][k] + dist[g][k][j]);
                }
            }
        }
    }
    for (int g = 0; g < m - 1; g++) {
        for (int k = 0; k < 10; k++) {
            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 10; j++) {
                    dist_nx[g][i][j] = min(dist_nx[g][i][j], dist_nx[g][i][k] + dist[g + 1][k][j]);
                }
            }
        }
        for (int k = 0; k < 10; k++) {
            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 10; j++) {
                    dist_nx[g][i][j] = min(dist_nx[g][i][j], dist[g][i][k] + dist_nx[g][k][j]);
                }
            }
        }
    }
    build(0, m - 1, 0);
    for (int i = 0; i < q; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        if (u > v) {
            swap(u, v);
        }
        Node node = query(0, m - 1, u / 10, v / 10, 0);
        ll ans = node.dp[u % 10][v % 10];
        if (ans == INF) {
            ans = -1;
        }
        cout << ans << endl;
    }

    return 0;
}

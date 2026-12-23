//https://qoj.ac/contest/556/problem/2380
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 1000;

vector<int> adj[N];

int main() {
    IOS;
    int n;
    cin >> n;
    for (int i = 0; i < n * (n - 1) / 2; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        u--, v--;
        adj[u].push_back(w);
        adj[v].push_back(w);
    }
    ll ans = 0;
    for (int i = 0; i < n; i++) {
        sort(adj[i].begin(), adj[i].end());
        for (int j = 0; j < n - 2; j += 2) {
            ans += adj[i][j + 1];
        }
    }
    cout << ans;

    return 0;
}

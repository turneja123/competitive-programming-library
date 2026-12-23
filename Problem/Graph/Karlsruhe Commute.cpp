//https://qoj.ac/contest/4935/problem/29060
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int M = 1e4 + 5;
const int N = 2e7 + 5;

vector<int> a[M];

int sz[N];
int parent[N];

int dsu_find(int a) {
    if (parent[a] == a) {
        return a;
    }
    return parent[a] = dsu_find(parent[a]);
}

void dsu_unite(int a, int b) {
    a = dsu_find(a);
    b = dsu_find(b);
    if (a == b) {
        return;
    }
    if (sz[b] > sz[a]) {
        swap(a, b);
    }
    sz[a] += sz[b];
    parent[b] = a;
}

int main() {
    IOS;
    int n, m, k;
    cin >> n >> m >> k;
    int ptr = n;
    for (int i = 0; i < m; i++) {
        int s;
        cin >> s;

        for (int j = 0; j < s; j++) {
            int u;
            cin >> u;
            u--;
            a[i].push_back(u);
        }
        for (int j = s - 2; j > 0; j--) {
            a[i].push_back(a[i][j]);
        }
        s = a[i].size();
        int g = __gcd(k, s);
        ptr += g;
    }
    for (int i = 0; i < ptr; i++) {
        sz[i] = 1;
        parent[i] = i;
    }

    ptr = n;
    for (int i = 0; i < m; i++) {
        int s = a[i].size();
        int g = __gcd(k, s);
        for (int j = 0; j < s; j++) {
            int u = a[i][j];
            dsu_unite(u, ptr + j % g);
        }
        ptr += g;
    }
    if (dsu_find(0) == dsu_find(n - 1)) {
        cout << "possible";
    } else {
        cout << "impossible";
    }


    return 0;
}

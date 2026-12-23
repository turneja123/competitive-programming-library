//https://qoj.ac/contest/636/problem/1654
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 1e5 + 5;

ll m[N];
ll p[N];
int byM[N];
int rest[N];

set<pair<ll, int>> lft;
set<pair<ll, int>> rs;
set<pair<ll, int>> rp;
set<pair<ll, int>> un;

bool calc(int n, int k) {
    lft.clear(), rs.clear(), rp.clear(), un.clear();
    ll sl = 0, sr = 0;
    vector<bool> used(n, false);
    for (int i = 0; i < k; i++) {
        int j = byM[i];
        lft.insert({m[j] + p[j], j});
        sl += m[j];
        used[j] = true;
    }
    int e = 0;
    for (int i = 0; i < n; i++) {
        if (!used[rest[i]]) {
            int j = rest[i];
            if (e < k) {
                rs.insert({m[j] + p[j], j});
                rp.insert({p[j], j});
                sr += p[j];
            } else {
                un.insert({m[j], j});
            }
            e++;
        }
    }
    while (sl < sr) {
        if (lft.empty()) {
            return false;
        }
        ll cur = sl - sr;
        int x = lft.begin()->second;
        lft.erase(lft.begin());
        sl -= m[x];
        rs.insert({m[x] + p[x], x});
        rp.insert({p[x], x});
        sr += p[x];

        int cand[2] = {rs.rbegin()->second, rp.rbegin()->second};
        ll best = LLONG_MIN;
        int by = -1, bz = -1;
        for (int t = 0; t < 2; t++) {
            int y = cand[t];
            int z = y;
            if (!un.empty() && un.rbegin()->first > m[y]) {
                z = un.rbegin()->second;
            }
            ll val = sl + m[z] - (sr - p[y]);
            if (val > best) {
                best = val;
                by = y;
                bz = z;
            }
        }
        if (best <= cur) {
            return false;
        }
        rs.erase({m[by] + p[by], by});
        rp.erase({p[by], by});
        sr -= p[by];
        un.insert({m[by], by});
        un.erase({m[bz], bz});
        lft.insert({m[bz] + p[bz], bz});
        sl += m[bz];
    }
    return true;
}

int main() {
    IOS;
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> m[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> p[i];
    }
    for (int i = 0; i < n; i++) {
        byM[i] = i;
        rest[i] = i;
    }
    sort(byM, byM + n, [&](int a, int b) {
        return m[a] > m[b];
    });
    sort(rest, rest + n, [&](int a, int b) {
        return p[a] < p[b];
    });
    int l = 1, r = n / 2, ans = 0;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (calc(n, mid)) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    cout << ans << endl;

    return 0;
}

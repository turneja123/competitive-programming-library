//https://codeforces.com/contest/2285/problem/D
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 2e5 + 5;
const ll M = 1e9 + 7;

ll inv[N];
ll fact[N];
ll factinv[N];

ll binomial(ll n, ll k) {
    if (n < k) {
        return 0;
    }
    if (n == 0 || k == 0) {
        return 1;
    }

    return fact[n] * factinv[k] % M * factinv[n - k] % M;
}

int main() {
    IOS;
    fact[0] = 1, factinv[0] = 1;
    for (int i = 1; i < N; i++) {
        inv[i] = (i == 1 ? 1 : M - (M / i) * inv[M % i] % M);
        fact[i] = fact[i - 1] * i % M;
        factinv[i] = factinv[i - 1] * inv[i] % M;
    }
    int t;
    cin >> t;
    while (t--) {
        int n, m, q;
        cin >> n >> m >> q;
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }
        vector<int> b = a;
        reverse(b.begin(), b.end());

        int k = 0;
        ll sa = 0, sb = 0;
        map<ll, vector<int>> mp;
        for (int i = 0; i < n; i++) {
            sa += a[i], sb += b[i];
            mp[sa - sb].push_back(i);
            if (sa == sb) {
                k++;
            }
        }
        k--;

        for (int i = 0; i < q; i++) {
            int j, d;
            cin >> j >> d;
            d = -d;
            j--;
            int l = j, r = n - 1 - j;
            if (l > r) {
                swap(l, r);
                d = -d;
            }
            int cur = k;
            auto it = mp.find(d);
            if (it != mp.end()) {
                cur += lower_bound((it->second).begin(), (it->second).end(), r) - lower_bound((it->second).begin(), (it->second).end(), l);
            }

            it = mp.find(0);
            cur -= lower_bound((it->second).begin(), (it->second).end(), r) - lower_bound((it->second).begin(), (it->second).end(), l);
            cout << binomial(cur, m - 1) << endl;
        }
    }
    return 0;
}

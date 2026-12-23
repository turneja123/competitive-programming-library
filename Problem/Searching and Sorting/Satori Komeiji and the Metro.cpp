//https://codeforces.com/contest/2287/problem/B
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

int main() {
    IOS;
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        vector<ll> pref(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
            pref[i] = (i == 0 ? 0 : pref[i - 1]) + a[i];
        }
        ll ans = pref[n - 1];

        for (int i = 0; i < n - 1; i++) {

            int l = i + 1, r = n - 1;
            while (l <= r) {
                int mid = (l + r) / 2;

                ll fi = pref[i] + pref[n - 1] - pref[mid - 1];
                ll se = pref[mid - 1];
                if (fi >= se) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
                ans = min(ans, max({fi, se, pref[n - 1] - pref[i]}));
            }
        }
        cout << ans << endl;

    }

    return 0;
}

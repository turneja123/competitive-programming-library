//https://qoj.ac/contest/556/problem/2379
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int INF = 1e9;


int main() {
    IOS;
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }
    sort(b.begin(), b.end());
    int ans = 0;
    for (int i = 0; i < n; i++) {
        int cur = INF;
        auto it = lower_bound(b.begin(), b.end(), a[i]);
        if (it != b.end()) {
            cur = min(cur, *it - a[i]);
        }
        if (it != b.begin()) {
            it--;
            cur = min(cur, a[i] - *it);
        }
        ans = max(ans, cur);
    }
    cout << ans;

    return 0;
}

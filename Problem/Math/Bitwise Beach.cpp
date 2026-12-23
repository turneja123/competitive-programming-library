//https://qoj.ac/contest/3347/problem/17151
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);


int main() {
    IOS;
    int n;
    cin >> n;

    vector<int> fx(n + 1, 0);
    string s;
    cin >> s;
    int cur = 1;
    for (int i = 0; i < n - 1; i++) {
        if (s[i] == '1') {
            fx[cur]++;
            cur = 0;
        }
        cur++;
    }
    fx[cur]++;

    vector<int> fy(n + 1, 0);
    cin >> s;
    cur = 1;
    for (int i = 0; i < n - 1; i++) {
        if (s[i] == '1') {
            fy[cur]++;
            cur = 0;
        }
        cur++;
    }
    fy[cur]++;

    vector<int> d;
    for (int i = 1; i <= n; i++) {
        if (fx[i] % 2 == 1) {
            d.push_back(i);
        }
    }
    ll ans = 0;
    for (int i = 1; i <= n; i++) {
        if (fy[i] % 2 == 1) {
            for (int x : d) {
                ans ^= (ll)i * x;
            }
        }
    }
    cout << ans;

    return 0;
}

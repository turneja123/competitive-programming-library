//https://codeforces.com/contest/2262/problem/A2
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 1e5 + 5;
const ll M = 1e9 + 7;

int mx[N];
int bad[N];
ll dp[N];

int main() {
    IOS;
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        for (int i = 0; i <= n; i++) {
            mx[i] = -1;
            bad[i] = 0;
            dp[i] = 0;
        }

        for (int i = 1; i <= n; i++) {
            int x;
            cin >> x;
            int l = 0, r = i - 1;
            for (int j = 0; j <= x; j++) {
                if (j != x) {
                    mx[min(n, r + 1)] = max(mx[min(n, r + 1)], l);
                } else {
                    bad[l]++;
                    bad[min(n, r + 1)]--;
                }


                l += i, r += i;
                if (l >= n) {
                    break;
                }
            }
        }
        ll pref = 1;
        int l = -1, cur = 0;
        for (int i = 0; i < n; i++) {
            cur += bad[i];
            while (l < mx[i]) {
                if (l == -1) {
                    pref = (pref - 1 + M) % M;
                } else {
                    pref = (pref - dp[l] + M) % M;
                }
                l++;
            }
            if (cur == 0) {
                dp[i] = pref;
            }
            pref = (pref + dp[i]) % M;
        }
        while (l < mx[n]) {
            if (l == -1) {
                pref = (pref - 1 + M) % M;
            } else {
                pref = (pref - dp[l] + M) % M;
            }
            l++;
        }
        cout << pref << endl;
    }
    return 0;
}

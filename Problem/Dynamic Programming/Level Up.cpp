//https://qoj.ac/contest/556/problem/2372
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 505;
const ll INF = 1e18;

tuple<int, int, int, int> a[N];
ll dp[N][N];
ll dp_nx[N][N];

int main() {
    IOS;
    int n, s1, s2;
    cin >> n >> s1 >> s2;
    for (int i = 0; i < n; i++) {
        int x, t, y, r;
        cin >> x >> t >> y >> r;
        a[i] = {x, t, y, r};
    }
    sort(a, a + n);
    for (int j = 0; j <= s1; j++) {
        for (int k = 0; k <= s2; k++) {
            dp[j][k] = INF;
            dp_nx[j][k] = INF;
        }
    }
    dp[0][0] = 0;
    for (int i = 0; i < n; i++) {
        auto [x, t, y, r] = a[i];
        for (int j = 0; j <= s1; j++) {
            for (int k = 0; k <= s2; k++) {
                if (dp[j][k] == INF) {
                    continue;
                }
                int k_nx = min(s2, k + y);
                dp_nx[j][k_nx] = min(dp_nx[j][k_nx], dp[j][k] + r);
                if (j == s1) {
                    continue;
                }
                if (j + x < s1) {
                    dp_nx[j + x][k] = min(dp_nx[j + x][k], dp[j][k] + t);
                } else {
                    k_nx = min(s2, k + j + x - s1);
                    dp_nx[s1][k_nx] = min(dp_nx[s1][k_nx], dp[j][k] + t);
                }
            }
        }
        for (int j = 0; j <= s1; j++) {
            for (int k = 0; k <= s2; k++) {
                dp[j][k] = min(dp[j][k], dp_nx[j][k]);
                dp_nx[j][k] = INF;
            }
        }
    }
    cout << (dp[s1][s2] == INF ? -1 : dp[s1][s2]);

    return 0;
}

//https://qoj.ac/contest/636/problem/1651
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 1e6 + 5;
const int M = 1e9 + 7;

ll dp[N];

int main() {
    IOS;
    int n;
    cin >> n;
    dp[n] = 1;
    for (int i = n - 1; i > 4; i--) {
        dp[i] = (dp[i + 1] + 1) % M;
        for (int j = 2; (i - 1) * j <= n; j++) {
            dp[i] = (dp[i] + dp[(i - 1) * j] + dp[(i - 1) * j + 1] + dp[(i - 1) * j + 2]) % M;
        }
    }
    ll ans = 4;
    for (int i = 5; i <= n; i++) {
        ans = (ans + 4 * dp[i]) % M;
    }
    ans = ans * n % M;
    if (n == 1) {
        ans = 1;
    } else if (n == 2) {
        ans = 2;
    } else if (n == 3) {
        ans = 6;
    }
    cout << ans;


    return 0;
}

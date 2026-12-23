//https://codeforces.com/contest/2287/problem/A1
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 102;

int dp[N][N];
int dp_nx[N][N];



int main() {
    IOS;
    int t;
    cin >> t;
    while (t--) {
        int x, y, n;
        cin >> x >> y >> n;
        string s;
        cin >> s;
        for (int j = 0; j <= 100; j++) {
            for (int k = 0; k <= 100; k++) {
                dp[j][k] = 0;
            }
        }
        dp[x][y] = 1;
        int ans = x + y;

        for (int i = 0; i < n; i++) {

            for (int j = 0; j <= x + i; j++) {
                for (int k = 0; k <= y + i; k++) {
                    if (dp[j][k]) {
                        if (s[i] == '+') {
                            if (j > 0) {
                                dp_nx[j - 1][k + 1] = 1;
                            }
                            if (k > 0) {
                                dp_nx[j][k + 1] = 1;
                            }
                        } else {
                            if (j > 0) {
                                dp_nx[j - 1][k] = 1;
                            }
                            if (k > 0) {
                                dp_nx[j + 1][k - 1] = 1;
                            }
                        }
                    }
                }
            }
            for (int j = 0; j <= x + i + 1; j++) {
                for (int k = 0; k <= y + i + 1; k++) {
                    dp[j][k] = dp_nx[j][k];
                    if (dp[j][k]) {
                        ans = max(ans, j + k);
                    }
                    dp_nx[j][k] = 0;
                }
            }
        }
        cout << ans << endl;

    }

    return 0;
}

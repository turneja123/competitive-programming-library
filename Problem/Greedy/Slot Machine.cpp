//https://qoj.ac/contest/2522/problem/14609
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

//#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

int main() {
    IOS;
    int n, k;
    cin >> n >> k;

    auto ask = [&](int i, int j) -> int {
        cout << i + 1 << " " << j << endl;
        int k;
        cin >> k;
        if (k == 1) {
            exit(0);
        }
        return k;
    };

    for (int i = 0; i < n; i++) {
        vector<pair<int, int>> outs;
        for (int j = 1; j <= n; j++) {
            int k = ask(i, 1);
            outs.push_back({k, j});
        }
        sort(outs.begin(), outs.end());
        reverse(outs.begin(), outs.end());
        ask(i, outs[0].second);
    }
    vector<int> ans(n, 0);

    for (int i = 1; i < n; i++) {
        int x = 1, y = 1;

        int b = ask(0, 1);
        int c = ask(i, 1);

        if (b == n - 1 && c == n) {
            ans[i] = 1;
        } else if (b == n - 1 && c == n - 2) {
            for (int j = 2; j <= n; j++) {
                int k = ask(i, 1);
                y++;
                if (k == n - 1) {
                    ans[i] = j;
                    break;
                }
            }
        } else {
            int ok = 0;
            for (int j = 2; j <= n; j++) {
                int k = ask(i, 1);
                y++;
                if (k == n) {
                    ok = 1;
                    ans[i] = j;
                    break;
                }
            }
            if (!ok) {
                ans[i] = 1;
            }
        }
        ask(0, -x);
        ask(i, -y);
    }
    for (int i = 1; i < n; i++) {
        ask(i, ans[i]);
    }

    return 0;
}

//https://atcoder.jp/contests/abc135/tasks/abc135_e
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 2e5 + 5;

ll add[N][2];

int main() {
    IOS;
    ll K;
    cin >> K;
    int x, y;
    cin >> x >> y;

    auto solve = [&](int n, int pri) -> int {
        //cout << n << endl;
        n += abs(n * K - x - y) % 2;
        for (int step = 0; step < 2; step++) {
            ll cur[2];
            cur[0] = 0, cur[1] = 0;
            ll goal[2];
            goal[0] = x + y, goal[1] = x - y;

            vector<tuple<int, int, ll, int>> turn;
            for (int i = 0; i < n; i++) {
                int d = K, j = i;
                for (int k = 0; k < 2; k++) {
                    int f;
                    if (step == 0) {
                        if (i == 0) {
                            f = k != 0;
                        } else {
                            f = k == 0;
                        }
                    } else {
                        if (i == 1) {
                            f = k != 0;
                        } else {
                            f = k == 0;
                        }
                    }

                    turn.push_back({f, k, -d, j});
                }
            }
            sort(turn.begin(), turn.end());


            for (auto [f, k, d, j] : turn) {
                d = -d;
                if (f == 0) {
                    if (cur[k] <= goal[k]) {
                        add[j][k] = d;
                    } else {
                        add[j][k] = -d;
                    }

                } else {
                    if (cur[k] <= goal[k]) {
                        add[j][k] = min(goal[k] - cur[k], d);
                        if (add[j][k] % 2 != d % 2) {
                            add[j][k]--;
                        }

                    } else {
                        add[j][k] = max(goal[k] - cur[k], -d);
                        if (abs(add[j][k]) % 2 != d % 2) {
                            add[j][k]++;
                        }
                    }
                }
                cur[k] += add[j][k];
            }
            if (cur[0] == goal[0] && cur[1] == goal[1]) {
                int ok = 1;
                vector<pair<ll, ll>> ans;
                auto out = [&](ll a, ll b) -> void {
                    ll x = (a + b) / 2;
                    ll y = (a - b) / 2;
                    ans.push_back({x, y});

                };
                ll x = 0, y = 0;

                for (int i = 0; i < n; i++) {
                    x += add[i][0];
                    y += add[i][1];
                    out(x, y);
                }
                if (ok && pri) {
                    cout << n << endl;
                    for (auto [x, y] : ans) {
                        cout << x << " " << y << endl;
                    }
                }
                if (ok) {
                    return 1;
                }
            }
        }
        return 0;
    };

    int l = 1, r = 2e5, spl = -1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (solve(mid, 0)) {
            r = mid - 1;
            spl = mid;
        } else {
            l = mid + 1;
        }
    }

    if (spl == -1) {
        cout << spl << endl;
    } else {
        solve(spl, 1);
    }


    return 0;
}

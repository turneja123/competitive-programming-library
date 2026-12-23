//https://codeforces.com/contest/2068/problem/H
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
    int n;
    cin >> n;
    int x, y;
    cin >> x >> y;

    n--;
    vector<pair<ll, int>> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i].first;
        a[i].second = i;
    }
    sort(a.begin(), a.end());
    reverse(a.begin(), a.end());

    for (int step = 0; step < 2; step++) {
        ll cur[2];
        cur[0] = 0, cur[1] = 0;
        ll goal[2];
        goal[0] = x + y, goal[1] = x - y;

        vector<tuple<int, int, ll, int>> turn;
        for (int i = 0; i < n; i++) {
            auto [d, j] = a[i];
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

                turn.push_back({f, k, d, j});
            }
        }
        sort(turn.begin(), turn.end());


        for (auto [f, k, d, j] : turn) {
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
            out(x, y);

            for (int i = 0; i < n; i++) {
                x += add[i][0];
                y += add[i][1];
                out(x, y);
            }
            if (ok) {
                cout << "YES" << endl;
                for (auto [x, y] : ans) {
                    cout << x << " " << y << endl;
                }
                return 0;
            }


        }
    }
    cout << "NO";


    return 0;
}

//https://atcoder.jp/contests/abc486/tasks/abc486_f
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const ll INF = 2e18;

int main() {
    IOS;
    int t;
    cin >> t;
    while (t--) {
        int n; ll m;
        cin >> n >> m;
        vector<pair<ll, ll>> a;
        for (int i = 0; i < n; i++) {
            ll x, y;
            cin >> x >> y;
            a.push_back({x, y});
        }
        a.push_back({INF, 0});
        sort(a.begin(), a.end());
        priority_queue<pair<ll, ll>> pq;
        map<ll, ll> costs;

        for (int i = 0; i < n; i++) {
            ll lf = a[i].first + 1, rt = a[i + 1].first - 1;
            costs[0]++;
            costs[1]--;
            if (a[i].second > 1) {
                pq.push({a[i].first, a[i].second - 1});
            }
            while (lf <= rt && pq.size()) {
                auto [x, y] = pq.top();
                pq.pop();
                ll take = min(rt - lf + 1, y);
                ll base = lf - x;
                costs[base]++;
                costs[base + take]--;
                lf += take;
                if (y - take > 0) {
                    pq.push({x, y - take});
                }
            }
        }
        ll l = costs.begin()->first;
        ll cur = 0;

        auto sum = [&](ll l, ll r) -> __int128 {
            return (__int128)r * (r + 1) / 2 - (__int128) l * (l - 1) / 2;
        };
        ll ans = 0;
        for (auto [x, y] : costs) {
            ll r = x - 1;
            if (l > r) {
                l = x;
                cur += y;
                continue;
            }

            if ((__int128)cur * sum(l, r) <= m) {
                m -= (__int128)cur * sum(l, r);
                ans += cur * (r - l + 1);
            } else {
                ll L = l, R = r, spl = -1;
                while (L <= R) {
                    ll mid = (L + R) / 2;
                    if ((__int128)cur * sum(l, mid) <= m) {
                        spl = mid;
                        L = mid + 1;
                    } else {
                        R = mid - 1;
                    }
                }

                if (spl != -1) {
                    m -= (__int128)cur * sum(l, spl);
                    ans += cur * (spl - l + 1);
                    spl++;
                } else {
                    spl = l;
                }
                ans += m / spl;
                break;
            }

            l = x;
            cur += y;
        }
        cout << ans << endl;
    }
    return 0;
}

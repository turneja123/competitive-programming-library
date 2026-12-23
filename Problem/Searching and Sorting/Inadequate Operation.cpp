//https://qoj.ac/contest/2511/problem/14113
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
    vector<int> ord;
    map<int, vector<int>> mp;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        ord.push_back(a);
        mp[a].push_back(i);
    }
    sort(ord.begin(), ord.end());
    ord.erase(unique(ord.begin(), ord.end()), ord.end());

    set<pair<int, int>> ivals;
    ll ans = 0;
    int cur = 0;
    auto cost = [&](int x) -> int {
        return (x + 1) / 2;
    };

    for (int i = ord.size() - 1; i >= 0; i--) {\
        for (int j : mp[ord[i]]) {
            if (ivals.empty()) {
                cur += cost(1);
                ivals.insert({j, j});
                continue;
            }
            int l = j, r = j;

            auto R = ivals.lower_bound({j + 1, -1});
            if (R != ivals.end() && R->first == j + 1) {
                cur -= cost(R->second - R->first + 1);
                r = R->second;
                ivals.erase(R);
            }
            auto L = ivals.lower_bound({j, -1});
            if (L != ivals.begin()) {
                L--;
                if (L->second == j - 1) {
                    cur -= cost(L->second - L->first + 1);
                    l = L->first;
                    ivals.erase(L);
                }
            }
            cur += cost(r - l + 1);
            ivals.insert({l, r});
        }
        ll mul = (i == 0 ? ord[i] : ord[i] - ord[i - 1]);
        ans += mul * cur;
    }
    cout << ans;

    return 0;
}

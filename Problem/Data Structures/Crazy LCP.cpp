//https://arena.petlja.org/sr-Latn-RS/competition/arhiva-bc-2018-01qualsr1#tab_145170
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 1e5 + 5;
const ll P = 26, Q = 53;
const ll M = 1e9 + 7;

vector<pair<int, int>> event[N];
vector<pair<int, int>> query[N];

int main() {
    IOS;
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<string> s(n);
        vector<ll> ord;
        for (int i = 0; i < n; i++) {
            cin >> s[i];
            ll p = 0, q = 0;
            for (int j = 0; j < s[i].size(); j++) {
                int c = s[i][j] - 'a' + 1;
                p = (p * P + c) % M;
                q = (q * Q + c) % M;
                ord.push_back(p + (q << 32));
            }
        }
        sort(ord.begin(), ord.end());
        ord.erase(unique(ord.begin(), ord.end()), ord.end());
        auto id = [&](ll h) -> int {
            return lower_bound(ord.begin(), ord.end(), h) - ord.begin();
        };
        int m = ord.size();
        vector<int> last(m, -1);

        for (int i = 0; i < n; i++) {
            ll p = 0, q = 0;
            for (int j = 0; j < s[i].size(); j++) {
                int c = s[i][j] - 'a' + 1;
                p = (p * P + c) % M;
                q = (q * Q + c) % M;
                int ind = id(p + (q << 32));
                if (last[ind] != -1) {
                    int l = last[ind], r = i;
                    event[l].push_back({r, j + 1});
                }
                last[ind] = i;
            }
        }

        int q;
        cin >> q;
        vector<int> ans(q, 0);
        for (int i = 0; i < q; i++) {
            int l, r;
            cin >> l >> r;
            l--, r--;
            query[l].push_back({r, i});
        }

        set<pair<int, int>> st;
        auto ins = [&](int x, int y) -> void {
            if (st.empty()) {
                st.insert({x, y});
                return;
            }
            auto it = st.lower_bound({x + 1, -1});
            if (it != st.begin()) {
                it--;
                if (it->second >= y) {
                    return;
                }

            }
            it = st.lower_bound({x, -1});
            while (it != st.end() && it->second <= y) {
                it = st.erase(it);
            }
            st.insert({x, y});
        };
        ins(0, 0);
        for (int i = n - 1; i >= 0; i--) {
            for (auto [r, s] : event[i]) {
                ins(r, s);
            }
            for (auto [r, j] : query[i]) {
                auto it = st.lower_bound({r + 1, -1});
                it--;
                ans[j] = it->second;
            }
            event[i].clear();
            query[i].clear();
        }
        for (int i = 0; i < q; i++) {
            cout << ans[i] << endl;
        }
    }

    return 0;
}

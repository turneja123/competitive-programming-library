//https://codeforces.com/contest/2262/problem/B
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 2e5 + 5;

struct BIT {
    int n;
    vector<ll> t;
    BIT(int _n) {
        n = _n;
        t.assign(n + 1, 0);
    }
    void upd(int i, ll val) {
        i++;
        if (i <= 0) {
            return;
        }
        for (; i <= n; i += (i & -i)) {
            t[i] += val;
        }
    }
    ll query(int i) {
        i++;
        ll ans = 0;
        for (; i >= 1; i -= (i & -i)) {
            ans += t[i];
        }
        return ans;
    }
    ll query(int l, int r) {
        return query(r) - query(l - 1);
    }
};

int a[N];
int p[N];

int main() {
    IOS;
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }
        for (int i = 0; i < n; i++) {
            cin >> p[i];
            p[i]--;
        }
        vector<int> ans;
        ans.push_back(0);
        set<int> st;
        st.insert(p[n - 1]);
        BIT bit(n);
        for (int i = n - 2; i >= 0; i--) {
            int j = p[i];

            int l = j;
            auto it = st.lower_bound(j);
            if (it != st.begin()) {
                it--;
                ll s = a[*it] + bit.query(*it, j);
                if (s >= a[j]) {
                    l = *it;
                    bit.upd(j, a[j]);
                } else {
                    st.insert(j);
                }
            } else {
                st.insert(j);
            }
            it = st.upper_bound(l);
            while (it != st.end()) {
                ll s = a[l] + bit.query(l, *it);
                if (s >= a[*it]) {
                    bit.upd(*it, a[*it]);
                    it = st.erase(it);
                } else {
                    break;
                }
            }
            ans.push_back(st.size() - 1);
        }
        for (int i = n - 1; i >= 0; i--) {
            cout << ans[i] << " ";
        }
        cout << endl;
    }
    return 0;
}

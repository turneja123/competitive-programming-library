//https://qoj.ac/contest/2511/problem/14111
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

int calc(vector<int> a, vector<ll> d, int j, int x) {
    int n = a.size();
    vector<int> ans(n, 0);
    ans[j] = x;
    multiset<int> st;
    for (int i = 0; i < n; i++) {
        st.insert(a[i]);
    }
    st.erase(st.find(x));
    for (int i = j - 1; i >= 0; i--) {
        auto it = st.find(d[i + 1] - d[i] - ans[i + 1]);
        if (it == st.end()) {
            return 0;
        }
        ans[i] = *it;
        st.erase(it);
    }
    for (int i = j + 1; i < n; i++) {
        auto it = st.find(d[i] - d[i - 1] - ans[i - 1]);
        if (it == st.end()) {
            return 0;
        }
        ans[i] = *it;
        st.erase(it);
    }
    for (int i = 0; i < n; i++) {
        cout << ans[i] << " ";
    }
    return 1;
}


int main() {
    IOS;
    int n;
    cin >> n;
    vector<ll> d(n, 0);
    vector<int> a(n, 0);
    for (int i = 0; i < n; i++) {
        cin >> d[i];
    }

    int mn = 1e9;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        mn = min(mn, a[i]);
    }

    vector<ll> c(n, 0);
    for (int i = 1; i < n; i++) {
        c[i] = d[i] - d[i - 1] - c[i - 1];
    }
    int pos[2] = {0, 1};
    for (int i = 0; i < n; i++) {
        if (c[i] < c[pos[i % 2]]) {
            pos[i % 2] = i;
        }
    }
    if (calc(a, d, pos[0], mn)) {
        return 0;
    }
    if (n > 1 && calc(a, d, pos[1], mn)) {
        return 0;
    }



    return 0;
}

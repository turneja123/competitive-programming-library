//https://qoj.ac/contest/2828/problem/16125
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

int n;

int get(int x, int y) {
    if (y == 0) {
        return x;
    }
    if (x == n) {
        return n + y;
    }
    if (y == n) {
        return 3 * n - x;
    }
    if (x == 0) {
        return 4 * n - y;
    }
    return -1;
}

int main() {
    IOS;
    cin >> n;
    vector<pair<int, int>> v;
    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        int a = get(x1, y1), b = get(x2, y2);
        if (a != -1 && b != -1) {
            v.push_back(make_pair(a, i));
            v.push_back(make_pair(b, i));
        }
    }
    sort(v.begin(), v.end());
    stack<int> st;
    for (auto [t, i] : v) {
        if (st.size() && st.top() == i) {
            st.pop();
        } else {
            st.push(i);
        }
    }
    string ans = "YES";
    if (st.size()) {
        ans = "NO";
    }
    cout << ans << endl;
    return 0;
}

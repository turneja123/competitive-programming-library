//https://atcoder.jp/contests/arc234/tasks/arc234_a
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 3e5 + 5;
const ll M = 998244353;

int a[N];
ll pw[N];

int main() {
    IOS;
    int n;
    cin >> n;
    tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> t;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        pw[i] = (i == 0 ? 1 : pw[i - 1] * 2) % M;
        t.insert(a[i]);
    }
    ll ans = 0;
    int l = 0, r = n - 1, last = 1;
    while (l < r) {
        int cur = a[l] < a[r];
        int x = (cur ? a[r--] : a[l++]);
        t.erase(x);
        if (last != cur) {
            ans++;
            last = cur;
        }
        int j = t.size() - t.order_of_key(x);
        if (j) {
            ans += pw[j - 1];
        }
    }
    cout << ans % M;

    return 0;
}

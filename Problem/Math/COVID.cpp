//https://qoj.ac/contest/2511/problem/14107
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 1005;
const int K = 15;

int mask[N];
int f[1 << K];
int ct[N];

vector<int> val[1 << K];

int main() {
    IOS;
    int n, m;
    cin >> n >> m;
    for (int j = 0; j < m; j++) {
        int k;
        cin >> k;
        for (int i = 0; i < k; i++) {
            int x;
            cin >> x;
            x--;
            mask[x] |= 1 << j;
        }
    }
    int full = (1 << m) - 1;
    for (int i = 0; i < n; i++) {
        f[mask[i]]++;
    }
    for (int j = 0; j < m; j++) {
        for (int s = 0; s < 1 << m; s++) {
            int c = s & (1 << j);
            if (c) {
                f[s] += f[s ^ (1 << j)];
            }
        }
    }
    for (int i = 0; i < n; i++) {
        int t = full ^ mask[i];
        if (val[t].size()) {
            continue;
        }
        for (int s = t; s > 0; s = (s - 1) & t) {
            int e = f[full ^ s] - 1;
            if (__builtin_popcount(s) % 2 == 1) {
                ct[e]++;
            } else {
                ct[e]--;
            }
        }
        val[t].resize(n);
        int carry = 0;
        for (int e = 0; e < n; e++) {
            int cur = ct[e] + carry;
            int bit = cur & 1;
            val[t][n - 1 - e] = bit;
            carry = (cur - bit) / 2;
            ct[e] = 0;
        }
    }
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int i, int j) {
        int x = full ^ mask[i], y = full ^ mask[j];
        if (val[x] != val[y]) {
            return val[x] > val[y];
        }
        return i < j;
    });
    for (int i : ord) {
        cout << i + 1 << " ";
    }

    return 0;
}

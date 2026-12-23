//https://qoj.ac/contest/2522/problem/14604
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 205;

char a[N][N];

int main() {
    IOS;
    int n, m;
    cin >> n >> m;
    int x, y;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < m; j++) {
            a[i][j] = s[j];
            if (a[i][j] == 'S') {
                x = i, y = j;
            }
        }
    }
    string s;
    cin >> s;
    map<char, int> mp;
    mp['N'] = 0;
    mp['S'] = 1;
    mp['W'] = 2;
    mp['E'] = 3;
    vector<pair<int, int>> dir{{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    int ans = 0;
    vector<vector<int>> perms;
    vector<int> cur(4, 0);

    iota(cur.begin(), cur.end(), 0);
    do {
        perms.push_back(cur);

    } while (next_permutation(cur.begin(), cur.end()));

    vector<vector<int>> ok = perms;
    for (int i = 0; i < s.size(); i++) {
        vector<vector<int>> nx;
        rep:for (auto cur : ok) {
            int ok = 0;
            for (int j = 0; j < 4; j++) {
                int id = cur[j];
                auto [dx, dy] = dir[id];
                if (x + dx >= 0 && x + dx < n && y + dy >= 0 && y + dy < m && a[x + dx][y + dy] != '#') {
                    ok = id == mp[s[i]];
                    break;
                }
            }
            if (ok) {
                nx.push_back(cur);
            }
        }
        if (nx.empty()) {
            ans++;
            ok = perms;
            goto rep;
        } else {
            ok = nx;
        }
        x += dir[mp[s[i]]].first;
        y += dir[mp[s[i]]].second;

    }
    cout << ans;

    return 0;
}

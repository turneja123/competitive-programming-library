//https://codeforces.com/contest/2068/problem/F
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 2e5 + 5;

string a[N];
int ptr[N];

int main() {
    IOS;
    int n;
    cin >> n;
    set<int> ids;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        ids.insert(i);
    }
    string s;
    cin >> s;
    string ans = "";
    int j = 0;
    while (ids.size()) {
        char c = '-';
        for (int i : ids) {
            if (a[i][ptr[i]] != s[j]) {
                c = a[i][ptr[i]];
                break;
            }
        }
        if (c == '-') {
            c = s[j];
            j++;
        }
        if (j == s.size()) {
            cout << "NO";
            return 0;
        }
        ans += c;
        vector<int> rem;
        for (int i : ids) {
            if (a[i][ptr[i]] == c) {
                ptr[i]++;
            }
            if (ptr[i] == a[i].size()) {
                rem.push_back(i);
            }
        }
        for (int i : rem) {
            ids.erase(i);
        }
    }
    cout << "YES" << endl;
    cout << ans;

    return 0;
}

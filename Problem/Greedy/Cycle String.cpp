//https://qoj.ac/contest/556/problem/2374
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

int main() {
    IOS;
    string s;
    cin >> s;
    int n = s.size();
    vector<int> f(26, 0);

    for (int i = 0; i < n; i++) {
        f[s[i] - 'a']++;
    }
    vector<pair<int, int>> a;
    for (int i = 0; i < 26; i++) {
        if (f[i] > 0) {
            a.push_back({f[i], i});
        }
    }
    sort(a.begin(), a.end());
    reverse(a.begin(), a.end());
    if (a.size() == 1) {
        cout << "NO";
        return 0;
    }
    if (n == 2) {
        cout << "YES" << endl;
        cout << s;
        return 0;
    }
    if (a.size() == 2 && a.back().first == 1) {
        cout << "NO";
        return 0;
    }
    if (n == 4) {
        cout << "YES" << endl;
        sort(s.begin(), s.end());
        cout << s;
        return 0;
    }
    if (a.size() == 2 && a.back().first == 2) {
        cout << "NO";
        return 0;
    }
    cout << "YES" << endl;
    string ans = "";
    for (auto [ct, c] : a) {
        for (int i = 0; i < ct; i++) {
            ans += 'a' + c;
        }
    }

    swap(ans[n / 2], ans[n - 2]);

    cout << ans;
    return 0;







    return 0;
}

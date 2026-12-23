//https://codeforces.com/contest/2287/problem/A2
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

//#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

int main() {
    IOS;
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        string s = "";
        for (int i = 0; i < 999; i++) {
            if (i % 3 == 0) {
                s += '+';
            } else {
                s += '-';
            }
        }
        cout << s << endl;
        int k;
        cin >> k;
        cout << (n + (k + 2) / 3) << endl;

    }

    return 0;
}

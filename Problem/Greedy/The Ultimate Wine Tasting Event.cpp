//https://codeforces.com/contest/2068/problem/J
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

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        string s;
        cin >> s;
        n = n * 2;
        for (int i = 0; i < n; i++) {
            if (s[i] == 'W') {
                s[i] = '0';
            } else {
                s[i] = '1';
            }
        }
        int j = -1, ct = 0;
        for (int i = 0; i < n / 2; i++) {
            if (j == -1 && s[i] == '1') {
                j = i;
            }
            if (s[i] == '0') {
                ct++;
            }
        }
        if (ct % 2 != 0) {
            cout << "NO" << endl;
            continue;
        }
        if (j != -1) {
            int ct_half = 0;
            for (int i = 0; i < j; i++) {
                if (s[i] == '0') {
                    ct_half++;
                }
            }
            if (ct_half < ct / 2) {
                cout << "NO" << endl;
                continue;
            }
        }


        j = -1, ct = 0;
        for (int i = n / 2; i < n; i++) {
            if (s[i] == '0') {
                j = i;
            }
            if (s[i] == '1') {
                ct++;
            }
        }
        if (ct % 2 != 0) {
            cout << "NO" << endl;
            continue;
        }
        if (j != -1) {
            int ct_half = 0;
            for (int i = n / 2; i < j; i++) {
                if (s[i] == '1') {
                    ct_half++;
                }
            }
            if (ct_half > ct / 2) {
                cout << "NO" << endl;
                continue;
            }
        }
        cout << "YES" << endl;
    }

    return 0;
}

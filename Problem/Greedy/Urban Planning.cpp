//https://qoj.ac/contest/1964/problem/10311
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 2025;

char ans[N][N];

ll calc(ll n) {
    return n * (n - 1) / 2 * n * (n - 1) / 2;
}

int main() {
    IOS;
    ll k;
    cin >> k;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            ans[i][j] = '.';
        }
    }
    if (k == 0) {
        cout << N << " " << N << endl;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                cout << ans[i][j];
            }
            cout << endl;
        }
        return 0;
    }

    int b = 2;
    for (int i = 2; i <= N; i++) {
        if (calc(i) <= k) {
            b = i;
        } else {
            break;
        }
    }
    k -= calc(b);
    for (int i = 0; i < b; i++) {
        for (int j = 0; j < b; j++) {
            ans[i][j] = '#';
        }
    }
    int ok = 1;
    for (int i = 0; i < N && ok; i++) {
        for (int j = b; j < N && ok; j++) {
            if (k >= i * j) {
                k -= i * j;
                ans[i][j] = '#';
            }
        }
    }

    int r = b + 1, c = 0;

    int s = 23;
    while (k > 0) {
        if (calc(s) > k) {
            s--;
            continue;
        }
        k -= calc(s);
        for (int i = 0; i < s; i++) {
            for (int j = 0; j < s; j++) {
                ans[i + r][j + c] = '#';
            }
        }
        c += s + 1;
    }
    cout << N << " " << N << endl;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << ans[i][j];
        }
        cout << endl;
    }




    return 0;
}

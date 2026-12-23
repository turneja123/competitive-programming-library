//https://arena.petlja.org/sr-Latn-RS/competition/arhiva-bc-2018-01qualsr1#tab_145173
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const ll INF = 1e18;

int main() {
    IOS;
    while (1) {

        ll k, m;
        cin >> k >> m;
        if (k == 0) {
            break;
        }
        ll best = INF; int who = -1;

        ll pw = 1;
        vector<ll> p;
        for (int i = 0; i < 60; i++) {
            p.push_back(pw);
            pw *= m;
            if (pw > k) {
                break;
            }
        }

        for (int j = p.size() - 1; j >= 0; j--) {
            ll n = k;
            ll cur = j;
            for (int i = j; i >= 0; i--) {
                cur += n / p[i];
                n %= p[i];
            }
            if (cur <= best) {
                best = cur;
                who = j;
            }
        }
        string s = "";
        for (int i = who; i >= 0; i--) {
            for (int j = 0; j < k / p[i]; j++) {
                s += 'S';
            }
            k %= p[i];
            if (i != 0) {
                s += 'M';
            }
        }
        cout << best << " " << s << endl;

    }

    return 0;
}

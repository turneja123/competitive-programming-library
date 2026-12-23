//https://www.spoj.com/problems/TRACTOR/
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int N = 32;

string rk = "23456789TJQKA";
string su = "HSCD";
string names[4] = {"Alice", "Bob", "Charles", "David"};

int lv[54];
int cat[54];
int pts[54];
int pc[N];

vector<int> tr;
int pairs_ct, w;

void init(int ms, int r) {
    for (int i = 0; i < 52; i++) {
        int s = i / 13, x = i % 13 + 2;
        pts[i] = (x == 5 ? 5 : (x == 10 || x == 13 ? 10 : 0));
        if (x == r) {
            lv[i] = (s == ms ? 25 : 24);
            cat[i] = 4;
        } else {
            lv[i] = (s == ms ? 12 : 0) + x - 2 - (x > r);
            cat[i] = (s == ms ? 4 : s);
        }
    }
    lv[52] = (ms == -1 ? 25 : 26);
    lv[53] = lv[52] + 1;
    cat[52] = 4, cat[53] = 4;
    pts[52] = 0, pts[53] = 0;
}

vector<int> parse(string &s) {
    vector<int> v;
    for (int i = 0; i < s.size(); i += 2) {
        if (s[i] == 'B') {
            v.push_back(52);
        } else if (s[i] == 'R') {
            v.push_back(53);
        } else {
            v.push_back(su.find(s[i]) * 13 + rk.find(s[i + 1]));
        }
    }
    return v;
}

void build(vector<int> &v) {
    int cnt[54] = {};
    memset(pc, 0, sizeof(pc));
    for (int c : v) {
        cnt[c]++;
    }
    for (int i = 0; i < 54; i++) {
        if (cnt[i] == 2) {
            pc[lv[i]]++;
        }
    }
}

int dfs(int i) {
    if (i == tr.size()) {
        return 0;
    }
    for (int e = N - 1; e >= tr[i] - 1; e--) {
        int ok = 1;
        for (int j = e - tr[i] + 1; j <= e; j++) {
            ok &= (pc[j] > 0);
        }
        if (!ok) {
            continue;
        }
        for (int j = e - tr[i] + 1; j <= e; j++) {
            pc[j]--;
        }
        int f = dfs(i + 1);
        for (int j = e - tr[i] + 1; j <= e; j++) {
            pc[j]++;
        }
        if (f != -1) {
            return e;
        }
    }
    return -1;
}

int honor(vector<int> &v) {
    build(v);
    int tot = 0, mx = -1, mxp = -1, need = pairs_ct;
    for (int c : v) {
        mx = max(mx, lv[c]);
    }
    for (int i = 0; i < N; i++) {
        tot += pc[i];
        if (pc[i]) {
            mxp = i;
        }
    }
    for (int x : tr) {
        need += x;
    }
    if (tot < need) {
        return -1;
    }
    if (tr.size()) {
        return dfs(0);
    }
    return (pairs_ct ? mxp : mx);
}

int trick(vector<int> h[]) {
    build(h[0]);
    tr.clear();
    while (1) {
        int len = 0, bl = 0, be = 0;
        for (int i = 0; i < N; i++) {
            len = (pc[i] ? len + 1 : 0);
            if (len >= bl) {
                bl = len, be = i;
            }
        }
        if (bl < 2) {
            break;
        }
        for (int i = be - bl + 1; i <= be; i++) {
            pc[i]--;
        }
        tr.push_back(bl);
    }
    pairs_ct = 0;
    for (int i = 0; i < N; i++) {
        pairs_ct += pc[i];
    }
    w = (tr.size() ? 2 * tr[0] : (pairs_ct ? 2 : 1));
    int thr = (h[0].size() != w), lc = cat[h[0][0]], best = 0, bv = honor(h[0]);
    for (int j = 1; j < 4; j++) {
        int c0 = cat[h[j][0]], ok = 1;
        for (int c : h[j]) {
            ok &= (cat[c] == c0);
        }
        if (!ok || (c0 != lc && c0 != 4) || (thr && (lc == 4 || c0 != 4))) {
            continue;
        }
        int v = honor(h[j]);
        if (v > bv) {
            bv = v, best = j;
        }
    }
    return best;
}

int main() {
    IOS;
    int t;
    cin >> t;
    for (int tt = 1; tt <= t; tt++) {
        string m, d, a, b;
        cin >> m >> d >> a >> b;
        ll cr[2];
        cr[0] = (isdigit(a[0]) ? stoi(a) : (int)rk.find(a[0]) + 2);
        cr[1] = (isdigit(b[0]) ? stoi(b) : (int)rk.find(b[0]) + 2);
        int dl = find(names, names + 4, d) - names, ctm = dl % 2;
        init((m == "O" ? -1 : (int)su.find(m[0])), cr[ctm]);
        ll fp = 0, all = 0;
        int ld = dl, played = 0;
        while (played < 25) {
            vector<int> h[4];
            for (int j = 0; j < 4; j++) {
                string s;
                cin >> s;
                h[j] = parse(s);
            }
            played += h[0].size();
            ld = (ld + trick(h)) % 4;
            int sum = 0;
            for (int j = 0; j < 4; j++) {
                for (int c : h[j]) {
                    sum += pts[c];
                }
            }
            all += sum;
            if (ld % 2 != ctm) {
                fp += sum;
            }
        }
        if (ld % 2 != ctm) {
            fp += (200 - all) << w;
        }
        int up = ctm;
        ll k;
        if (fp == 0) {
            k = 3;
        } else if (fp < 40) {
            k = 2;
        } else if (fp < 80) {
            k = 1;
        } else {
            up ^= 1;
            k = (fp - 80) / 40;
        }
        cr[up] += k;
        cout << "Case #" << tt << ":" << endl;
        cout << fp << endl;
        if (cr[up] > 14) {
            cout << "Winner: Team " << up + 1 << endl;
        } else {
            cout << rk[cr[0] - 2] << " " << rk[cr[1] - 2] << " " << names[(dl + (fp < 80 ? 2 : 1)) % 4] << endl;
        }
    }

    return 0;
}

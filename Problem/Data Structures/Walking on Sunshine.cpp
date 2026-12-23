//https://qoj.ac/contest/2522/problem/14612
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl "\n"
#define ll long long
#define IOS ios_base::sync_with_stdio(false); cin.tie(nullptr);

const int MAX = 5e6;
const int MOV = 1e6;

struct Node {
    int l;
    int r;
    int mn;
    int ct_mn;
    int lazy;

    Node() {
        l = -1;
        r = -1;
        mn = MAX;
        ct_mn = 0;
        lazy = 0;
    }

    Node(int _l, int _r) {
        l = -1;
        r = -1;
        mn = 0;
        ct_mn = _r - _l + 1;
        lazy = 0;
    }

};

Node nodes[MAX];
int idx = 0;

void apply(int l, int r, int node) {
    nodes[node].mn += nodes[node].lazy;
    if (l != r) {
        int mid = (l + r) / 2;
        if (nodes[node].l == -1) {
            nodes[node].l = idx;
            nodes[idx++] = Node(l, mid);
        }
        if (nodes[node].r == -1) {
            nodes[node].r = idx;
            nodes[idx++] = Node(mid + 1, r);
        }
        nodes[nodes[node].l].lazy += nodes[node].lazy;
        nodes[nodes[node].r].lazy += nodes[node].lazy;
    }
    nodes[node].lazy = 0;
}

void incUpdate(int l, int r, int node, int lq, int rq, int add) {
    if (lq > r || rq < l) {
        return;
    }
    apply(l, r, node);
    if (l >= lq && r <= rq) {
        nodes[node].lazy += add;
        return;
    }
    int mid = (l + r) / 2;
    incUpdate(l, mid, nodes[node].l, lq, rq, add);
    incUpdate(mid + 1, r, nodes[node].r, lq, rq, add);
    apply(l, mid, nodes[node].l);
    apply(mid + 1, r, nodes[node].r);
    nodes[node].mn = min(nodes[nodes[node].l].mn, nodes[nodes[node].r].mn);
    nodes[node].ct_mn = 0;
    if (nodes[nodes[node].l].mn == nodes[node].mn) {
        nodes[node].ct_mn += nodes[nodes[node].l].ct_mn;
    }
    if (nodes[nodes[node].r].mn == nodes[node].mn) {
        nodes[node].ct_mn += nodes[nodes[node].r].ct_mn;
    }
}

int query(int l, int r, int node, int lq, int rq) {
    if (l > rq || r < lq) {
        return 0;
    }
    apply(l, r, node);
    if (l >= lq && r <= rq) {
        return (nodes[node].mn == 0 ? nodes[node].ct_mn : 0);
    }
    int mid = (l + r) / 2;
    int ans = 0;
    ans += (nodes[node].l == -1 ? mid - l + 1 : query(l, mid, nodes[node].l, lq, rq));
    ans += (nodes[node].r == -1 ? r - mid : query(mid + 1, r, nodes[node].r, lq, rq));
    return ans;
}

int main() {
    IOS;
    int n, xc, yc, xa, ya;
    cin >> n >> xc >> yc >> xa >> ya;
    nodes[idx++] = Node(0, 2 * MOV);
    yc += MOV, ya += MOV;
    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        y1 += MOV, y2 += MOV;
        incUpdate(0, 2 * MOV, 0, y1 + 1, y2, 1);
    }
    if (yc <= ya) {
        cout << 0 << endl;
    } else {
        cout << query(0, 2 * MOV, 0, ya + 1, yc) << endl;
    }


    return 0;
}

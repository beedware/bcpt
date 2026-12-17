#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = a; i < (b); ++i)
#define sz(x) (int)(x).size()
#define all(x) begin(x), end(x)
using vi = vector<int>;

bool same(vi a) {
    rep (i, 1, sz(a)) {
        if (a[i] != a[i - 1]) return false;
    }
    return true;
}

void solve() {
    int n = 3;
    vi p(n);
    cin >> p[0] >> p[1] >> p[2];
    sort(all(p));
    if (p[0] + 1 == p[1] && p[1] == p[2] - 1)
        cout << "YES" << endl;
    else
        cout << "NO" << endl;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int t; cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
